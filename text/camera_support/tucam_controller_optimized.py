"""Checked TUCam acquisition for MATLAB (drop-in public method names).

No camera is opened at import time. Use TUCam_app.py and its matching DLL.
Mode numbers are camera dependent: inspect get_camera_diagnostics(), then set a
reported value or exact label. Original files and camera EEPROM are not modified.
"""
import ctypes
import datetime
import importlib
import json
import math
import os
import threading
import time


class SDKCallError(RuntimeError):
    def __init__(self, operation, code):
        self.operation, self.code = operation, int(code) & 0xFFFFFFFF
        super().__init__(f"{operation}: SDK status 0x{self.code:08X}")


def validate_frame_identifiers(frames, counter_previously_available=False):
    """Audit optional SDK identifiers without inventing a hardware counter.

    The vendor Python guide documents FRAME.uiIndex as reserved. A never-changing
    field is unavailable, not evidence of a dropped frame. Once progression has
    been observed, keep checking it, including earlier repeated values. Native
    timestamps are separate: informative timestamps must increase strictly.
    Exact trigger intervals require an explicit Cicero timing model.
    """
    errors, warnings = [], []
    indexes = [int(f['uiIndex']) & 0xFFFFFFFF for f in frames]
    deltas = [(b-a) & 0xFFFFFFFF for a,b in zip(indexes,indexes[1:])]
    changes = sum(d != 0 for d in deltas)
    available = bool(counter_previously_available or changes)
    counter = dict(state='available' if available else 'unavailable',
        source='FRAME.uiIndex',scope='controller_session',observed_changes=changes,
        deferred_repeats=sum(d==0 for d in deltas),
        wrap_count=sum(b<a and d==1 for a,b,d in zip(indexes,indexes[1:],deltas)),
        reason='Observed counter progression' if available else 'Reserved field did not provide a changing counter')
    if available:
        for a,b,delta in zip(indexes,indexes[1:],deltas):
            if delta != 1:
                errors.append(f'Nonconsecutive SDK frame indexes: {a} -> {b}')
    else:
        warnings.append('FRAME.uiIndex is unavailable as a counter; it cannot prove trigger continuity')

    stamps = [f.get('dblTimeStamp') if f.get('sdk_header_metadata_available',False) else None
              for f in frames]
    finite = bool(stamps) and all(isinstance(t,(int,float)) and math.isfinite(t) for t in stamps)
    informative = finite and (any(t != 0 for t in stamps) or len(set(stamps))>1)
    intervals = [b-a for a,b in zip(stamps,stamps[1:])] if informative else []
    monotonic = all(delta>0 for delta in intervals) if informative else None
    timestamp = dict(state='available' if informative else 'unavailable',
        source='TUCAM_IMG_HEADER.dblTimeStamp',unit='ms',monotonic=monotonic,
        intervals_ms=intervals)
    if informative and not monotonic:
        errors.append('SDK timestamps repeat or move backwards within the sequence')
    elif not informative:
        warnings.append('SDK timestamps unavailable; frame identity is not verified by timestamps')
    identity = ('timestamp_order+count' if informative and monotonic else
                'counter_order+count' if available and all(d==1 for d in deltas) else
                'sdk_success_count_only')
    return dict(frame_index_counter=counter,timestamp_verification=timestamp,
                identity_verification=identity,errors=errors,warnings=warnings)


class TucamController:
    SOFTWARE_VERSION = '2026-10-20-frame-identity'
    SUCCESS = 1
    ABORT = 0x80000207
    TIMEOUT = 0x80000208

    def __init__(self, sdk_module=None, log_path=None):
        self.sdk = sdk_module or importlib.import_module('TUCam_app')
        self.Path = os.path.dirname(os.path.abspath(__file__)) + os.sep
        self.TUCAMINIT = self.sdk.TUCAM_INIT(0, self.Path.encode('utf-8'))
        self.TUCAMOPEN = self.sdk.TUCAM_OPEN(0, 0)
        self.m_frame = self.sdk.TUCAM_FRAME()
        self.m_fs = self.sdk.TUCAM_FILE_SAVE()
        self.is_capturing = False
        self.trigger_mode = 0
        self.log_path = log_path or os.path.join(os.path.dirname(__file__), 'tucam_debug.log')
        self.max_frames = 50
        self.bufferList = []
        self.bufferSize = 0
        self.captured_count = 0
        self.capture_thread = None
        self.stop_event = threading.Event()
        self._capture_ready = threading.Event()
        self._lock = threading.RLock()
        self._api_initialized = False
        self._allocated = False
        self._engine_running = False
        self._frame_descriptors = []
        self.expected_frames = None
        self.sequence_timeout_s = 120.0
        self.wait_timeout_ms = 100
        self._frame_format = self.sdk.TUFRM_FORMATS.TUFRM_FMT_RAW.value
        self.last_setting_result = {}
        self.last_error = ''
        self.last_sequence_status = {}
        self._settings = {}
        self._frame_counter_seen_change = False
        self._mode_recovery_error = ''

    def _log(self, msg):
        # Logging must never turn an SDK timeout into a capture failure.
        try:
            with open(self.log_path, 'a', encoding='utf-8') as stream:
                stamp = datetime.datetime.now().isoformat(timespec='milliseconds')
                stream.write(f'[{stamp}] {msg}\n')
        except OSError:
            pass

    def get_last_error(self):
        return self.last_error

    @staticmethod
    def _code(value):
        return int(value.value if hasattr(value, 'value') else value) & 0xFFFFFFFF

    def _status(self, name, *args):
        """Normalize Enum/int returns AND OleDLL HRESULT exceptions.

        The supplied TUCam.py uses OleDLL and Enum restypes, not errcheck. A
        failed SDK call may therefore return an Enum or raise an OSError. Never
        infer success from 'no exception'. Unknown exceptions remain fatal.
        """
        try:
            return self._code(getattr(self.sdk, name)(*args))
        except OSError as exc:
            code = getattr(exc, 'winerror', None)
            if code is None:
                code = getattr(exc, 'hresult', None)
            if code is None:
                raise
            return int(code) & 0xFFFFFFFF

    def _call(self, name, *args):
        code = self._status(name, *args)
        if code != self.SUCCESS:
            raise SDKCallError(name, code)
        return code

    @property
    def _handle(self):
        return self.TUCAMOPEN.hIdxTUCam

    def _idle(self):
        if not self._handle:
            raise RuntimeError('Camera is not connected')
        if (self.is_capturing or self._engine_running or
                (self.capture_thread is not None and self.capture_thread.is_alive())):
            raise RuntimeError('Stop and save the current sequence before changing settings')

    @staticmethod
    def _struct_dict(struct):
        return {name: getattr(struct, name) for name, _ in struct._fields_
                if isinstance(getattr(struct, name), (int, float))}

    @staticmethod
    def _write_json(path, payload):
        path = os.path.abspath(str(path))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path + '.tmp', 'w', encoding='utf-8') as stream:
            json.dump(payload, stream, ensure_ascii=False, indent=2, allow_nan=False)
        os.replace(path + '.tmp', path)

    def _id(self, kind, name_or_id):
        enum = getattr(self.sdk, 'TUCAM_ID' + kind)
        if isinstance(name_or_id, str):
            return getattr(enum, name_or_id).value
        return int(getattr(name_or_id, 'value', name_or_id))

    def _get_info(self, name_or_id):
        """Copy GetInfo outputs while its returned text pointer is valid.

        pText is in/out: a driver may fill our buffer OR replace pText with
        SDK-owned storage. Vendor GrabImage.py reads info.pText after the call;
        reading only storage.value loses strings returned by the latter driver.
        """
        info = self.sdk.TUCAM_VALUE_INFO()
        storage = ctypes.create_string_buffer(512)
        info.nID = self._id('INFO', name_or_id)
        info.pText = ctypes.cast(storage, ctypes.c_char_p)
        info.nTextSize = len(storage)
        self._call('TUCAM_Dev_GetInfo', self._handle, ctypes.pointer(info))
        # c_char_p access copies the returned NUL-terminated bytes immediately.
        return dict(value=info.nValue,
                    text=(info.pText or b'').decode('utf-8', errors='replace'))

    def _enum_text(self, kind, ident, value, channel=0):
        text_buffer = ctypes.create_string_buffer(256)
        text_attr = self.sdk.TUCAM_VALUE_TEXT()
        text_attr.nID, text_attr.dbValue = ident, float(value)
        text_attr.pText = ctypes.cast(text_buffer, ctypes.c_char_p)
        text_attr.nTextSize = len(text_buffer)
        args = [self._handle, ctypes.pointer(text_attr)]
        if kind == 'PROP':
            args.append(channel)
        code = self._status('TUCAM_' + kind.title() + '_GetValueText', *args)
        if code != self.SUCCESS:
            return None
        return (text_attr.pText or b'').decode('utf-8', errors='replace') or None

    def _feature(self, kind, name_or_id, channel=0):
        ident = self._id(kind, name_or_id)
        is_capa = kind == 'CAPA'
        attr = self.sdk.TUCAM_CAPA_ATTR() if is_capa else self.sdk.TUCAM_PROP_ATTR()
        if is_capa:
            attr.idCapa = ident
        else:
            attr.idProp, attr.nIdxChn = ident, channel
        prefix = 'TUCAM_Capa_' if is_capa else 'TUCAM_Prop_'
        self._call(prefix + 'GetAttr', self._handle, ctypes.pointer(attr))
        value = ctypes.c_int32() if is_capa else ctypes.c_double()
        args = [self._handle, ident, ctypes.pointer(value)]
        if not is_capa:
            args.append(channel)
        self._call(prefix + 'GetValue', *args)
        if is_capa:
            lo, hi, default, step = attr.nValMin, attr.nValMax, attr.nValDft, attr.nValStep
        else:
            lo, hi, default, step = attr.dbValMin, attr.dbValMax, attr.dbValDft, attr.dbValStep
        result = dict(id=ident, supported=True, minimum=lo, maximum=hi,
                      default=default, step=step, value=value.value,
                      text=self._enum_text(kind, ident, value.value, channel))
        # Properties can also be enumerations (notably Aries GLOBALGAIN).
        labels = []
        if all(math.isfinite(float(x)) for x in (lo, hi, step)) and step > 0:
            count = int(round((hi - lo) / step)) + 1
            if 0 < count <= 128:
                for i in range(count):
                    candidate = lo + i * step
                    label = self._enum_text(kind, ident, candidate, channel)
                    if label:
                        labels.append(dict(value=candidate, text=label))
        result['options'] = labels
        return result

    def get_camera_diagnostics(self, save_path=None):
        """Read capabilities, actual values and enum labels while idle; no writes."""
        with self._lock:
            self._idle()
            result = dict(timestamp=datetime.datetime.now().isoformat(),
                          information={}, capabilities={}, properties={},
                          frame=self._frame_metadata(self.m_frame),
                          sdk_wrapper='Checked Enum/int/HRESULT status; legacy TUCam.py')
            for item in self.sdk.TUCAM_IDINFO:
                if item.name == 'TUIDI_ENDINFO':
                    continue
                try:
                    result['information'][item.name] = self._get_info(item.value)
                except Exception as exc:
                    result['information'][item.name] = dict(error=str(exc))
            # Skip command-like IDs; they are not useful acquisition settings.
            skip = {'TUIDC_SENSORRESET', 'TUIDC_CAMPARASAVE', 'TUIDC_CAMPARALOAD'}
            for kind, output in (('CAPA', 'capabilities'), ('PROP', 'properties')):
                for item in getattr(self.sdk, 'TUCAM_ID' + kind):
                    if 'END' in item.name or item.name in skip:
                        continue
                    try:
                        result[output][item.name] = self._feature(kind, item.value)
                    except Exception as exc:
                        result[output][item.name] = dict(supported=False, error=str(exc))
            for name, struct_type, getter in (
                    ('roi', self.sdk.TUCAM_ROI_ATTR, 'TUCAM_Cap_GetROI'),
                    ('trigger', self.sdk.TUCAM_TRIGGER_ATTR, 'TUCAM_Cap_GetTrigger')):
                try:
                    attr = struct_type()
                    self._call(getter, self._handle, ctypes.pointer(attr))
                    result[name] = self._struct_dict(attr)
                except Exception as exc:
                    result[name] = dict(error=str(exc))
            try:
                result['temperature'] = self.get_temperature_status()
            except Exception as exc:
                result['temperature'] = dict(supported=False, error=str(exc))
            if save_path is not None:
                self._write_json(save_path, result)
            return result

    def _set_feature(self, kind, name_or_id, value, channel=0, rebuild=True):
        with self._lock:
            try:
                self._idle()
                feature = self._feature(kind, name_or_id, channel)
                if isinstance(value, str):
                    matches = [o['value'] for o in feature['options']
                               if o['text'].casefold() == value.casefold()]
                    if len(matches) != 1:
                        raise ValueError('Specify one exact label reported by diagnostics, or its numeric value')
                    value = matches[0]
                value = float(value)
                lo, hi, step = (feature[k] for k in ('minimum', 'maximum', 'step'))
                if not math.isfinite(value) or not lo <= value <= hi:
                    raise ValueError(f'Request {value} outside [{lo}, {hi}]')
                if step > 0 and not math.isclose((value-lo)/step, round((value-lo)/step), abs_tol=1e-6):
                    raise ValueError(f'Request {value} is not aligned to step {step}')
                args = [self._handle, feature['id']]
                if kind == 'CAPA':
                    if not value.is_integer():
                        raise ValueError('Capability requires an integer')
                    args.append(ctypes.c_int32(int(value)))
                else:
                    args.extend([ctypes.c_double(value), int(channel)])
                self._call('TUCAM_' + kind.title() + '_SetValue', *args)
                actual = self._feature(kind, feature['id'], channel)
                if not math.isclose(actual['value'], value, rel_tol=1e-6, abs_tol=1e-6):
                    raise RuntimeError(f"Readback {actual['value']} differs from requested {value}")
                # Resolution/readout/data layout may change after a mode change.
                if rebuild and self._allocated:
                    self._rebuild_buffers()
                self.last_setting_result = dict(success=True, kind=kind, requested=value, actual=actual)
                self._settings[f'{kind}:{feature["id"]}:{channel}'] = actual
                self._log(f'[Setting] {name_or_id} = {actual["value"]} ({actual["text"]})')
                return True
            except Exception as exc:
                self.last_setting_result = dict(success=False, error=str(exc))
                self._log(f'[Setting failed] {name_or_id}: {exc}')
                return False

    def set_capability(self, name_or_id, value):
        return self._set_feature('CAPA', name_or_id, value)

    def set_property(self, name_or_id, value, channel=0):
        # This SDK's temperature setter expects an encoded target, whereas the
        # same property's getter returns current Celsius. Generic readback would
        # therefore be physically meaningless.
        try:
            ident = self._id('PROP', name_or_id)
        except (AttributeError, ValueError, TypeError) as exc:
            self.last_setting_result = dict(success=False, error=str(exc))
            return False
        temperature_id = getattr(self.sdk.TUCAM_IDPROP, 'TUIDP_TEMPERATURE', None)
        if temperature_id is not None and ident == temperature_id.value:
            self.last_setting_result = dict(success=False, error='Use set_temperature_celsius() for temperature targets')
            return False
        gain_id = getattr(self.sdk.TUCAM_IDPROP, 'TUIDP_GLOBALGAIN', None)
        if gain_id is not None and ident == gain_id.value:
            if int(channel) != 0:
                self.last_setting_result = dict(success=False, error='Operation modes require channel 0')
                return False
            return self.set_operation_mode(value)
        return self._set_feature('PROP', name_or_id, value, int(channel))

    def _temperature_encoding(self):
        zero = self.sdk.TUCAM_VALUE_INFO()
        zero.nID = self.sdk.TUCAM_IDINFO.TUIDI_ZEROTEMPERATURE_VALUE.value
        self._call('TUCAM_Dev_GetInfo', self._handle, ctypes.pointer(zero))
        attr = self.sdk.TUCAM_PROP_ATTR()
        attr.idProp = self.sdk.TUCAM_IDPROP.TUIDP_TEMPERATURE.value
        attr.nIdxChn = 0
        self._call('TUCAM_Prop_GetAttr', self._handle, ctypes.pointer(attr))
        scale = 10.0 if math.isclose(attr.dbValMax, 1000.0) else 1.0
        return zero.nValue, scale, attr

    def get_temperature_status(self):
        """Current getter is Celsius; target getter is SDK-encoded (vendor sample)."""
        with self._lock:
            self._idle()
            zero, scale, attr = self._temperature_encoding()
            current, target = ctypes.c_double(), ctypes.c_double()
            self._call('TUCAM_Prop_GetValue', self._handle,
                       self.sdk.TUCAM_IDPROP.TUIDP_TEMPERATURE.value, ctypes.pointer(current), 0)
            self._call('TUCAM_Prop_GetValue', self._handle,
                       self.sdk.TUCAM_IDPROP.TUIDP_TEMPERATURE_TARGET.value, ctypes.pointer(target), 0)
            return dict(supported=True, current_C=current.value,
                        target_C=(target.value - zero) / scale, target_code=target.value,
                        zero_code=zero, code_per_C=scale,
                        minimum_C=(attr.dbValMin-zero)/scale,
                        maximum_C=(attr.dbValMax-zero)/scale)

    def set_temperature_celsius(self, temperature_c):
        """Set an encoded target, then verify TARGET; never compare to current C.

        Does not change the fan or enable an unsupported TEC capability.
        """
        with self._lock:
            try:
                self._idle()
                value = float(temperature_c)
                if not math.isfinite(value):
                    raise ValueError('Temperature must be finite Celsius')
                zero, scale, attr = self._temperature_encoding()
                code = zero + scale * value
                if not attr.dbValMin <= code <= attr.dbValMax:
                    raise ValueError(f'Temperature target {value} C is outside the camera range')
                if attr.dbValStep > 0 and not math.isclose((code-attr.dbValMin)/attr.dbValStep,
                        round((code-attr.dbValMin)/attr.dbValStep), abs_tol=1e-6):
                    raise ValueError('Temperature target is not aligned to camera step')
                self._call('TUCAM_Prop_SetValue', self._handle, attr.idProp, ctypes.c_double(code), 0)
                actual = self.get_temperature_status()
                if not math.isclose(actual['target_C'], value, rel_tol=1e-6, abs_tol=1e-6):
                    raise RuntimeError(f'Temperature target readback differs: {actual}')
                self.last_setting_result = dict(success=True, requested_C=value, actual=actual)
                self._settings['temperature'] = actual
                return True
            except Exception as exc:
                self.last_setting_result = dict(success=False, error=str(exc))
                self._log(f'[Temperature failed] {exc}')
                return False

    def _release_mode_buffers(self):
        """Release before changing a readout mode; never while capturing."""
        self._idle()
        if self._allocated:
            self._call('TUCAM_Buf_Release', self._handle)
            self._allocated = False
        self.bufferList, self._frame_descriptors = [], []
        self.bufferSize = 0
        self.m_frame = self.sdk.TUCAM_FRAME()

    @staticmethod
    def _operation_mode_value(feature, requested):
        options = feature['options']
        if isinstance(requested, str):
            matches = [o['value'] for o in options
                       if o['text'].strip().casefold() == requested.strip().casefold()]
            if len(matches) != 1:
                available = ', '.join(f"{o['text']}={o['value']:g}" for o in options) or '(none)'
                raise ValueError(f'Mode {requested!r} is not uniquely reported by SDK; available: {available}')
            value = float(matches[0])
        else:
            value = float(requested)
        lo, hi, step = (float(feature[k]) for k in ('minimum', 'maximum', 'step'))
        if not all(math.isfinite(v) for v in (value, lo, hi, step)) or step < 0:
            raise ValueError('Operation mode request or SDK range/step is invalid')
        if not lo <= value <= hi:
            raise ValueError(f'Request {value} outside [{lo}, {hi}]')
        if step > 0 and not math.isclose((value-lo)/step, round((value-lo)/step), abs_tol=1e-6):
            raise ValueError(f'Request {value} is not aligned to step {step}')
        if len([o for o in options if math.isclose(float(o['value']), value, abs_tol=1e-6)]) != 1:
            raise ValueError(f'Mode value {value:g} has no unique label reported by SDK')
        return value

    def set_operation_mode(self, mode):
        """Set a reported Aries gain/readout label or value while fully idle.

        Official GrabImage.py sets GLOBALGAIN before Buf_Alloc. Release our idle
        SDK buffer first, verify the new value, then allocate its new layout.
        A failed write/readback/allocation restores the previous mode and buffer
        when possible; incomplete recovery blocks capture until explicit retry
        succeeds or the user reconnects. No automatic mode selection is made.
        """
        with self._lock:
            phase, previous, value, released = 'validate', None, None, False
            try:
                self._idle()
                model = self._get_info('TUIDI_CAMERA_MODEL')['text']
                normalized = ''.join(c for c in model.casefold() if c.isalnum())
                if 'aries16' not in normalized and normalized not in ('a16', 'a16lt'):
                    raise ValueError(f'Aries 16 mode mapping is not verified for camera {model!r}; use diagnostics')
                previous = self._feature('PROP', 'TUIDP_GLOBALGAIN')
                value = self._operation_mode_value(previous, mode)
                if math.isclose(previous['value'], value, rel_tol=1e-6, abs_tol=1e-6):
                    # Some SDKs return INVALID_EQUAL when writing the active
                    # value. A verified no-op must not needlessly release it.
                    if (not self._allocated or len(self.bufferList) != self.max_frames
                            or self._mode_recovery_error):
                        phase = 'allocate_buffers'
                        self._rebuild_buffers()
                    actual = previous
                else:
                    phase = 'release_buffers'
                    self._release_mode_buffers()
                    released = True
                    phase = 'set_value'
                    self._call('TUCAM_Prop_SetValue', self._handle, previous['id'], ctypes.c_double(value), 0)
                    phase = 'readback'
                    actual = self._feature('PROP', previous['id'])
                    if not math.isclose(actual['value'], value, rel_tol=1e-6, abs_tol=1e-6):
                        raise RuntimeError(f"Readback {actual['value']} differs from requested {value}")
                    phase = 'allocate_buffers'
                    self._rebuild_buffers()
                self._mode_recovery_error = ''
                self.last_error = ''
                self.last_setting_result = dict(success=True, kind='PROP', phase='complete',
                    requested=value, previous=previous, actual=actual)
                self._settings[f'PROP:{previous["id"]}:0'] = actual
                self._log(f'[Operation mode] {actual["text"]} = {actual["value"]}; verified buffers')
                return True
            except Exception as exc:
                detail = f'{phase}: {exc}'
                recovery = dict(attempted=False, success=None)
                actual = None
                if released and previous is not None:
                    recovery['attempted'] = True
                    try:
                        # Alloc can have succeeded before Python pool creation
                        # failed, so release any partial new allocation first.
                        self._release_mode_buffers()
                        current = self._feature('PROP', previous['id'])
                        if not math.isclose(current['value'], previous['value'], rel_tol=1e-6, abs_tol=1e-6):
                            self._call('TUCAM_Prop_SetValue', self._handle, previous['id'],
                                       ctypes.c_double(previous['value']), 0)
                        actual = self._feature('PROP', previous['id'])
                        if not math.isclose(actual['value'], previous['value'], rel_tol=1e-6, abs_tol=1e-6):
                            raise RuntimeError(f"Previous mode readback {actual['value']} differs from {previous['value']}")
                        self._rebuild_buffers()
                        recovery.update(success=True, actual=actual, buffers_restored=True)
                        self._settings[f'PROP:{previous["id"]}:0'] = actual
                        self._mode_recovery_error = ''
                        detail += f'; previous mode {actual["text"]} ({actual["value"]:g}) and buffers restored'
                    except Exception as recovery_exc:
                        recovery.update(success=False, error=str(recovery_exc), buffers_restored=False)
                        self._mode_recovery_error = str(recovery_exc)
                        detail += f'; recovery failed: {recovery_exc}; reconnect or explicitly retry mode before capture'
                elif phase != 'validate':
                    self._mode_recovery_error = str(exc)
                    detail += '; buffer state requires reconnect or an explicit successful mode retry'
                self.last_error = detail
                self.last_setting_result = dict(success=False, phase=phase, requested=value,
                    previous=previous, actual=actual, recovery=recovery, error=detail)
                self._log(f'[Operation mode failed] {detail}')
                return False

    def set_low_noise_mode(self):
        """Explicit opt-in through the same verified transaction as other modes."""
        return self.set_operation_mode('Low Noise')

    def connect_camera(self, idx=0):
        with self._lock:
            self.last_error = ''
            if self._handle:
                return True
            try:
                self._log(f'[Connecting] {self.SOFTWARE_VERSION}; controller={__file__}')
                self._call('TUCAM_Api_Init', ctypes.pointer(self.TUCAMINIT), 5000)
                self._api_initialized = True
                idx = int(idx)
                if not 0 <= idx < self.TUCAMINIT.uiCamCount:
                    raise ValueError(f'Camera index {idx}; camera count {self.TUCAMINIT.uiCamCount}')
                self.TUCAMOPEN = self.sdk.TUCAM_OPEN(idx, 0)
                self._call('TUCAM_Dev_Open', ctypes.pointer(self.TUCAMOPEN))
                if not self._handle:
                    raise RuntimeError('SDK returned a null camera handle')
                self._frame_counter_seen_change = False
                trigger = self.sdk.TUCAM_TRIGGER_ATTR()
                self._call('TUCAM_Cap_GetTrigger', self._handle, ctypes.pointer(trigger))
                self.trigger_mode = self.sdk.TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_STANDARD.value
                trigger.nTgrMode, trigger.nEdgeMode, trigger.nBufFrames = self.trigger_mode, 1, 1
                trigger.nExpMode, trigger.nDelayTm, trigger.nFrames = 0, 0, 1
                self._call('TUCAM_Cap_SetTrigger', self._handle, trigger)
                verify = self.sdk.TUCAM_TRIGGER_ATTR()
                self._call('TUCAM_Cap_GetTrigger', self._handle, ctypes.pointer(verify))
                if any(getattr(verify, key) != getattr(trigger, key) for key in (
                        'nTgrMode', 'nEdgeMode', 'nBufFrames', 'nExpMode', 'nDelayTm', 'nFrames')):
                    raise RuntimeError('Trigger readback mismatch')
                self._settings['trigger'] = self._struct_dict(verify)
                # Fixed exposure is essential for atoms/probe/dark comparison.
                if not self._set_feature('CAPA', 'TUIDC_ATEXPOSURE', 0, rebuild=False):
                    raise RuntimeError('Cannot verify automatic exposure is disabled')
                self._rebuild_buffers()
                self._mode_recovery_error = ''
                self._log('[Connected] Standard trigger, rising edge; automatic exposure OFF')
                return True
            except Exception as exc:
                self.last_error = str(exc)
                self._log(f'[Connect failed] {exc}')
                self.disconnect_camera()
                return False

    def CreateBuffers(self, num, size):
        """Allocate empty snapshot slots; Alloc does NOT promise initialized headers.

        The SDK keeps its own acquisition buffer. A slot is populated only after
        WaitForFrame returns SUCCESS, before the next Wait can replace the image.
        """
        if size <= 0 or size < self.m_frame.usHeader + self.m_frame.uiImgSize + self.m_frame.uiHstSize:
            raise RuntimeError('Insufficient custom buffer size')
        return [ctypes.create_string_buffer(size) for _ in range(int(num))]

    def _rebuild_buffers(self):
        self._idle()
        if self._allocated:
            self._call('TUCAM_Buf_Release', self._handle)
            self._allocated = False
        self.bufferList, self._frame_descriptors = [], []
        self.m_frame = self.sdk.TUCAM_FRAME()
        self.m_frame.ucFormatGet = self._frame_format
        self.m_frame.uiRsdSize = 1
        self._call('TUCAM_Buf_Alloc', self._handle, ctypes.pointer(self.m_frame))
        self._allocated = True
        self.bufferSize = int(self.m_frame.usHeader + self.m_frame.uiImgSize + self.m_frame.uiHstSize)
        if self.bufferSize <= 0 or self.m_frame.usWidth <= 0 or self.m_frame.usHeight <= 0:
            raise RuntimeError('SDK allocated an empty image')
        self.bufferList = self.CreateBuffers(self.max_frames, self.bufferSize)
        self._log(f'[Buffers] SDK-owned capture + {self.max_frames} empty snapshot slots x '
                  f'{self.bufferSize} bytes; {self._frame_metadata(self.m_frame)}')

    def set_exposure(self, is_auto, exposure_ms=8.0):
        with self._lock:
            if not self._set_feature('CAPA', 'TUIDC_ATEXPOSURE', int(bool(is_auto)), rebuild=False):
                return False
            if is_auto:
                return True
            requested = None
            try:
                self._idle()
                requested = float(exposure_ms)
                feature = self._feature('PROP', 'TUIDP_EXPOSURETM')
                lo, hi, step = (float(feature[k]) for k in ('minimum', 'maximum', 'step'))
                if not all(math.isfinite(v) for v in (requested, lo, hi, step)) or step < 0:
                    raise ValueError('Exposure request or camera range/step is invalid')
                if not lo <= requested <= hi:
                    raise ValueError(f'Exposure {requested} ms outside [{lo}, {hi}] ms')
                # Let the SDK quantize an in-range request. Its displayed step
                # may not describe the sensor line clock: e.g. 17 ms has been
                # read back as 17.003824915824914 ms on this camera. One Aries
                # line is 26.7 us (HDR) or 63.03 us (Low Noise); 0.07 ms is a
                # conservative bound. Do not relax exact gain/ROI validation.
                tolerance_ms = max(step, 0.07)
                self._call('TUCAM_Prop_SetValue', self._handle, feature['id'],
                           ctypes.c_double(requested), 0)
                actual = self._feature('PROP', feature['id'])
                actual_ms = float(actual['value'])
                result = dict(kind='PROP', requested=requested, requested_ms=requested,
                              actual=actual, actual_ms=actual_ms, grid_step_ms=step,
                              readback_tolerance_ms=tolerance_ms,
                              quantization_ms=actual_ms-requested)
                if not math.isfinite(actual_ms) or actual_ms <= 0 or abs(actual_ms-requested) > tolerance_ms + 1e-9:
                    self.last_setting_result = dict(success=False, **result,
                        error=f'Exposure readback {actual_ms} ms differs from request {requested} ms '
                              f'by more than {tolerance_ms} ms')
                    self._log(f'[Exposure failed] {self.last_setting_result["error"]}')
                    return False
                self.last_setting_result = dict(success=True, **result)
                self._settings[f'PROP:{feature["id"]}:0'] = actual
                self._log(f'[Exposure] requested={requested} ms, actual={actual_ms} ms, '
                          f'quantization={actual_ms-requested:+.9f} ms')
                return True
            except Exception as exc:
                self.last_setting_result = dict(success=False, requested_ms=requested, error=str(exc))
                self._log(f'[Exposure failed] {exc}')
                return False

    def get_exposure(self):
        try:
            value = ctypes.c_double()
            self._call('TUCAM_Prop_GetValue', self._handle,
                       self.sdk.TUCAM_IDPROP.TUIDP_EXPOSURETM.value, ctypes.pointer(value), 0)
            return value.value
        except Exception as exc:
            self._log(f'[Exposure read failed] {exc}')
            return 0.0

    def set_shutter_mode(self, mode):
        """Camera-reported enum. On Aries, 1 is Global Reset, NOT true global shutter."""
        return self.set_capability('TUIDC_SHUTTER', mode)

    def set_scientific_raw_mode(self, enabled=True):
        """Request RAW; verify actual layout instead of assuming RAW means 16 bits.

        Does not guess BITOFDEPTH/DATAFORMAT mode indexes. If not verified, select
        a reported high-bit-depth option with set_capability and call this again.
        """
        with self._lock:
            try:
                self._idle()
                self._frame_format = (self.sdk.TUFRM_FORMATS.TUFRM_FMT_RAW.value if enabled
                                      else self.sdk.TUFRM_FORMATS.TUFRM_FMT_USUAl.value)
                self._rebuild_buffers()
                result = self._frame_metadata(self.m_frame)
                self.last_setting_result = dict(success=(result['scientific_raw_16bit'] if enabled else True), actual=result)
                return result['scientific_raw_16bit'] if enabled else True
            except Exception as exc:
                self.last_setting_result = dict(success=False, error=str(exc))
                self._log(f'[RAW configuration failed] {exc}')
                return False

    def set_roi(self, h_offset, v_offset, width, height):
        with self._lock:
            try:
                self._idle()
                values = [int(x) for x in (h_offset, v_offset, width, height)]
                # Preserve the existing Aries grid; reject rather than silently shift ROI.
                if min(values[:2]) < 0 or min(values[2:]) <= 0 or any(v % 4 for v in values):
                    raise ValueError('Aries ROI offsets >=0 and size >0; all four values must be multiples of 4')
                roi = self.sdk.TUCAM_ROI_ATTR(1, *values)
                self._call('TUCAM_Cap_SetROI', self._handle, roi)
                actual = self.sdk.TUCAM_ROI_ATTR()
                self._call('TUCAM_Cap_GetROI', self._handle, ctypes.pointer(actual))
                if [actual.nHOffset, actual.nVOffset, actual.nWidth, actual.nHeight] != values:
                    raise RuntimeError('ROI readback differs from requested values')
                self._settings['roi'] = self._struct_dict(actual)
                self._rebuild_buffers()
                if self.m_frame.usWidth != values[2] or self.m_frame.usHeight != values[3]:
                    raise RuntimeError('Allocated frame dimensions differ from hardware ROI')
                return True
            except Exception as exc:
                self._log(f'[ROI failed] {exc}')
                return False

    def configure_sequence(self, expected_frames, timeout_s=120.0):
        with self._lock:
            if self.is_capturing:
                return False
            expected, timeout = int(expected_frames), float(timeout_s)
            if expected < 1 or expected >= self.max_frames or not math.isfinite(timeout) or timeout <= 0:
                raise ValueError('Expected frames must be 1..max_frames-1, and timeout must be positive')
            self.expected_frames, self.sequence_timeout_s = expected, timeout
            return True

    def _actual_settings_snapshot(self):
        """Small idle readback at each arm, including settings never set here."""
        result = dict(capabilities={}, properties={})
        for kind, names, output in (
            ('CAPA', ('TUIDC_ATEXPOSURE', 'TUIDC_SHUTTER', 'TUIDC_BITOFDEPTH',
                      'TUIDC_DATAFORMAT', 'TUIDC_PGAGAIN', 'TUIDC_FAN_GEAR'), 'capabilities'),
            ('PROP', ('TUIDP_GLOBALGAIN', 'TUIDP_EXPOSURETM'), 'properties')):
            for name in names:
                try:
                    result[output][name] = self._feature(kind, name)
                except Exception as exc:
                    result[output][name] = dict(supported=False, error=str(exc))
        try:
            result['temperature'] = self.get_temperature_status()
        except Exception as exc:
            result['temperature'] = dict(supported=False, error=str(exc))
        try:
            info = self.sdk.TUCAM_VALUE_INFO()
            info.nID = self.sdk.TUCAM_IDINFO.TUIDI_VALID_FRAMEBIT.value
            self._call('TUCAM_Dev_GetInfo', self._handle, ctypes.pointer(info))
            result['valid_frame_bits'] = dict(supported=True, value=int(info.nValue))
        except Exception as exc:
            result['valid_frame_bits'] = dict(supported=False, error=str(exc))
        for name, struct_type, getter in (
                ('roi', self.sdk.TUCAM_ROI_ATTR, 'TUCAM_Cap_GetROI'),
                ('trigger', self.sdk.TUCAM_TRIGGER_ATTR, 'TUCAM_Cap_GetTrigger')):
            try:
                attr = struct_type()
                self._call(getter, self._handle, ctypes.pointer(attr))
                result[name] = self._struct_dict(attr)
            except Exception as exc:
                result[name] = dict(error=str(exc))
        return result

    def _frame_metadata(self, frame, completed=False):
        names = ('usHeader', 'usOffset', 'usWidth', 'usHeight', 'uiWidthStep', 'ucDepth',
                 'ucFormat', 'ucChannels', 'ucElemBytes', 'ucFormatGet', 'uiIndex', 'uiImgSize', 'uiHstSize')
        result = {name: int(getattr(frame, name)) for name in names}
        # ucDepth is an OpenCV depth enum (CV_16U == 2), NOT a bit count.
        # Sensor effective bits are a separate SDK property/info measurement.
        pixel_types = {0: 'CV_8U', 1: 'CV_8S', 2: 'CV_16U', 3: 'CV_16S',
                       4: 'CV_32S', 5: 'CV_32F', 6: 'CV_64F'}
        result['pixel_type'] = pixel_types.get(int(frame.ucDepth), 'unknown')
        result['container_bits_per_channel'] = int(frame.ucElemBytes) * 8
        result['verification_state'] = 'completed_frame' if completed else 'allocated_layout_only'
        result['scientific_raw_16bit'] = bool(
            frame.ucFormatGet == self.sdk.TUFRM_FORMATS.TUFRM_FMT_RAW.value
            and frame.ucChannels == 1 and frame.ucElemBytes == 2 and frame.ucDepth == 2)
        return result

    def _error(self, message):
        self.last_sequence_status['errors'].append(str(message))
        self._log(f'[Capture error] {message}')

    def capture_loop(self):
        start = time.monotonic()
        try:
            for i in range(self.max_frames):
                if self.stop_event.is_set():
                    break
                address = ctypes.addressof(self.bufferList[i])
                self._capture_ready.set()
                while not self.stop_event.is_set():
                    if time.monotonic() - start > self.sequence_timeout_s:
                        raise TimeoutError('Sequence deadline exceeded while waiting for TTL')
                    code = self._status('TUCAM_Buf_WaitForFrame', self._handle,
                                        ctypes.pointer(self.m_frame), self.wait_timeout_ms)
                    if code == self.TIMEOUT:
                        self.last_sequence_status['wait_timeouts'] += 1
                        continue
                    if code == self.ABORT and self.stop_event.is_set():
                        return
                    if code != self.SUCCESS:
                        raise SDKCallError('TUCAM_Buf_WaitForFrame', code)
                    # No count increment until the successful frame is checked.
                    frame = self.sdk.TUCAM_FRAME.from_buffer_copy(bytes(self.m_frame))
                    total = int(frame.usHeader + frame.uiImgSize + frame.uiHstSize)
                    if total > self.bufferSize or total <= 0 or not frame.pBuffer:
                        raise RuntimeError('Frame layout exceeds the allocated pool')
                    if frame.usHeader < ctypes.sizeof(self.sdk.TUCAM_IMG_HEADER):
                        raise RuntimeError(f'Unsupported completed-frame header length {frame.usHeader}')
                    if frame.uiWidthStep * frame.usHeight > frame.uiImgSize or frame.uiWidthStep < frame.usWidth * frame.ucChannels * frame.ucElemBytes:
                        raise RuntimeError('Frame stride/payload is inconsistent')
                    if frame.usWidth != self.last_sequence_status['frame_layout']['usWidth'] or frame.usHeight != self.last_sequence_status['frame_layout']['usHeight']:
                        raise RuntimeError('Image dimensions changed during the sequence')
                    # Snapshot ONLY a completed frame, while self.m_frame retains
                    # the SDK-owned pointer for the next Wait. Never Attach a slot
                    # or assume Alloc has initialized the image header.
                    ctypes.memmove(address, frame.pBuffer, total)
                    frame.pBuffer = address
                    header = self.sdk.TUCAM_IMG_HEADER.from_buffer(self.bufferList[i])
                    header_matches = all(getattr(header, name) == getattr(frame, name) for name in
                        ('usHeader', 'usWidth', 'usHeight', 'uiWidthStep', 'uiImgSize'))
                    # Preserve the SDK header's original value BEFORE normalizing
                    # its descriptor prefix for independent storage/SDK TIFF IO.
                    raw_header_index = int(header.uiIndex) if header_matches else None
                    # FRAME and IMG_HEADER share the prefix BEFORE their pointer
                    # fields. Copy only that prefix, never sizeof(IMG_HEADER) from FRAME.
                    prefix_size = self.sdk.TUCAM_FRAME.pBuffer.offset
                    if prefix_size != self.sdk.TUCAM_IMG_HEADER.pImgData.offset:
                        raise RuntimeError('SDK descriptor/header prefix ABI differs')
                    ctypes.memmove(address, ctypes.addressof(frame), prefix_size)
                    header.pImgData = address + frame.usHeader
                    header.pImgHist = address + frame.usHeader + frame.uiImgSize
                    self._frame_descriptors.append(frame)
                    self.captured_count += 1
                    metadata = self._frame_metadata(frame, completed=True)
                    metadata.update(number=self.captured_count, file=f'{self.captured_count}.tif',
                                    host_monotonic_s=time.monotonic() - start,
                                    host_utc=datetime.datetime.now(datetime.timezone.utc).isoformat())
                    metadata['sdk_header_metadata_available'] = header_matches
                    metadata['raw_header_index'] = raw_header_index
                    for key in ('dblExposure', 'dblTimeStamp', 'dblTimeLast'):
                        value = float(getattr(header, key))
                        metadata[key] = value if header_matches and math.isfinite(value) else None
                    self.last_sequence_status['frames'].append(metadata)
                    if self.expected_frames is not None and self.captured_count > self.expected_frames:
                        self._error(f'Extra TTL/frame {self.captured_count}; expected {self.expected_frames}')
                    self._log(f'[Frame] #{self.captured_count} SDK index={frame.uiIndex}')
                    break
            else:
                self._error('Custom frame pool exhausted; sequence stopped to prevent overwrite')
        except Exception as exc:
            self._error(exc)
        finally:
            self._capture_ready.set()
            # Our snapshots are independent; stop the SDK acquisition on exit.
            if self._engine_running:
                try:
                    self._call('TUCAM_Cap_Stop', self._handle)
                    self._engine_running = False
                except Exception as exc:
                    self._error(exc)

    def start_sequence(self, expected_frames=None, timeout_s=None):
        with self._lock:
            if self.is_capturing:
                self._log('[Start refused] Previous sequence must be stopped and saved first')
                return False
            try:
                self._idle()
                if self._mode_recovery_error:
                    raise RuntimeError('Operation mode recovery is incomplete; reconnect or explicitly retry mode: '
                                       + self._mode_recovery_error)
                if expected_frames is not None:
                    self.configure_sequence(expected_frames, timeout_s or self.sequence_timeout_s)
                elif timeout_s is not None:
                    timeout = float(timeout_s)
                    if not math.isfinite(timeout) or timeout <= 0:
                        raise ValueError('timeout_s must be positive and finite')
                    self.sequence_timeout_s = timeout
                if not self._allocated or len(self.bufferList) != self.max_frames:
                    self._rebuild_buffers()
                # Clear old snapshots; Alloc is used only for the SDK buffer/layout.
                self._rebuild_buffers()
                self.captured_count, self._frame_descriptors = 0, []
                actual_settings = self._actual_settings_snapshot()
                self.last_sequence_status = dict(valid=False, expected_frames=self.expected_frames,
                    captured_frames=0, saved_frames=0, wait_timeouts=0, errors=[], warnings=[], frames=[],
                    started_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),
                    software_version=self.SOFTWARE_VERSION, acquisition_strategy='sdk_owned_snapshot',
                    frame_layout=self._frame_metadata(self.m_frame), settings=dict(self._settings),
                    actual_settings=actual_settings,
                    actual_exposure_ms=self.get_exposure(), timeout_s=self.sequence_timeout_s)
                auto = actual_settings['capabilities']['TUIDC_ATEXPOSURE']
                if not auto.get('supported') or auto.get('value') != 0:
                    self._error('Manual fixed exposure is not verified; quantitative sequence is invalid')
                if self.expected_frames is None:
                    self._log('[Warning] Expected frame count not configured; triplet integrity cannot be verified')
                self.stop_event.clear()
                self._capture_ready.clear()
                self._call('TUCAM_Cap_Start', self._handle, self.trigger_mode)
                self._engine_running, self.is_capturing = True, True
                self.capture_thread = threading.Thread(target=self.capture_loop, name='TUCamCapture', daemon=True)
                self.capture_thread.start()
                if not self._capture_ready.wait(2.0):
                    self._error('Capture thread did not become ready')
                    self._stop_capture()
                    return False
                return True
            except Exception as exc:
                self.last_error = str(exc)
                self._log(f'[Start failed] {exc}')
                return False

    def _stop_capture(self):
        self.stop_event.set()
        # Abort BEFORE join: an SDK wait may ignore its requested timeout.
        try:
            self._call('TUCAM_Buf_AbortWait', self._handle)
        except Exception as exc:
            self._error(exc)
        if self.capture_thread is not None:
            self.capture_thread.join(timeout=5.0)
            if self.capture_thread.is_alive():
                self._error('Capture thread did not exit; buffers retained, saving refused')
                return False
        if self._engine_running:
            try:
                self._call('TUCAM_Cap_Stop', self._handle)
                self._engine_running = False
            except Exception as exc:
                self._error(exc)
                return False
        self.is_capturing = False
        return True

    def end_sequence_and_save(self, save_dir):
        with self._lock:
            if not self.is_capturing:
                self._log('[Save refused] No active sequence')
                return 0
            save_dir = os.path.abspath(str(save_dir))
            if not self._stop_capture():
                return 0
            os.makedirs(save_dir, exist_ok=True)
            saved = 0
            for i, frame in enumerate(self._frame_descriptors):
                path = os.path.join(save_dir, str(i + 1))
                if os.path.exists(path + '.tif') or os.path.exists(path + '.tiff'):
                    self._error(f'Refusing to overwrite existing raw image: {path}.tif')
                    continue
                self.m_fs.nSaveFmt = self.sdk.TUIMG_FORMATS.TUFMT_TIF.value
                self.m_fs.pFrame = ctypes.pointer(frame)
                self.m_fs.pstrSavePath = path.encode('utf-8')
                try:
                    self._call('TUCAM_File_SaveImage', self._handle, self.m_fs)
                    if not os.path.exists(path + '.tif') and not os.path.exists(path + '.tiff'):
                        raise RuntimeError('SDK reported save success but no TIFF appeared')
                    import tifffile
                    filename = path + ('.tif' if os.path.exists(path + '.tif') else '.tiff')
                    with tifffile.TiffFile(filename) as image:
                        shape, dtype = image.series[0].shape, image.series[0].dtype
                    if frame.ucChannels == 1 and tuple(shape) != (frame.usHeight, frame.usWidth):
                        raise RuntimeError(f'TIFF dimensions {shape} differ from the captured frame')
                    if frame.ucElemBytes == 2 and dtype.name != 'uint16':
                        raise RuntimeError(f'SDK did not save 16-bit raw pixels: TIFF dtype={dtype}')
                    self.last_sequence_status['frames'][i]['tiff_dtype'] = dtype.name
                    saved += 1
                except Exception as exc:
                    self._error(f'Save frame {i + 1}: {exc}')
            status = self.last_sequence_status
            identity = validate_frame_identifiers(status['frames'],self._frame_counter_seen_change)
            self._frame_counter_seen_change |= identity['frame_index_counter']['observed_changes']>0
            for message in identity.pop('errors'):
                self._error(message)
            status['warnings'].extend(identity.pop('warnings'))
            status.update(identity)
            self._log(f'[Identity] {status["identity_verification"]}; '
                      f'counter={status["frame_index_counter"]["state"]}; '
                      f'timestamps={status["timestamp_verification"]["state"]}')
            status.update(captured_frames=self.captured_count, saved_frames=saved,
                          ended_utc=datetime.datetime.now(datetime.timezone.utc).isoformat())
            if self.expected_frames is not None and self.captured_count != self.expected_frames:
                self._error(f'Frame count mismatch: expected {self.expected_frames}, captured {self.captured_count}')
            # Never label an unverified 8-bit/RGB/processed stream as scientific RAW.
            status['scientific_raw_16bit'] = bool(status['frames'] and all(
                f['scientific_raw_16bit'] for f in status['frames']))
            if status['frames'] and not status['scientific_raw_16bit']:
                self._error('Captured stream is not verified mono RAW in a uint16 container')
            status['valid'] = bool(self.expected_frames is not None and not status['errors']
                                   and saved == self.captured_count == self.expected_frames
                                   and status['scientific_raw_16bit'])
            self._write_json(os.path.join(save_dir, 'capture_metadata.json'), status)
            self._log(f'[Saved] {saved} frames; valid={status["valid"]}')
            return saved

    def disconnect_camera(self):
        with self._lock:
            if self.is_capturing and not self._stop_capture():
                return False  # Never release memory still used by a live SDK thread.
            try:
                if self._handle:
                    if self._allocated:
                        self._call('TUCAM_Buf_Release', self._handle)
                        self._allocated = False
                    self._call('TUCAM_Dev_Close', self._handle)
                    self.TUCAMOPEN.hIdxTUCam = 0
                if self._api_initialized:
                    self._call('TUCAM_Api_Uninit')
                    self._api_initialized = False
                self.bufferList = []
                return True
            except Exception as exc:
                self._log(f'[Disconnect failed] {exc}')
                return False
