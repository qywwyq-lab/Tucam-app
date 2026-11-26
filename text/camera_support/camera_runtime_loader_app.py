"""Load the exact controller source under an isolated, content-addressed name.

MATLAB caches Python class method metadata, and importlib.reload does not update
existing instances. Compile the bytes we hash, bypassing timestamp-based .pyc.
The SDK module is deliberately reused; no device is opened by this loader.
"""
import ctypes
import hashlib
import importlib
import importlib.util
from pathlib import Path
import sys
import threading

_lock = threading.RLock()


def _require_idle(previous):
    if previous is None:
        return
    try:
        capturing = getattr(previous, 'is_capturing')
        engine = getattr(previous, '_engine_running', False)
        thread = getattr(previous, 'capture_thread', None)
        alive = thread is not None and thread.is_alive()
    except Exception as exc:
        raise RuntimeError('Cannot verify the previous controller is idle; keep it unchanged') from exc
    if capturing or engine or alive:
        raise RuntimeError('Acquisition is active; controller upgrade refused without stopping it')


def ensure_idle(previous=None):
    """Check before the MATLAB UI pauses an old polling timer."""
    _require_idle(previous)
    return True


def _load_source(path):
    path = Path(path).resolve(strict=True)
    source = path.read_bytes()
    digest = hashlib.sha256(str(path).encode('utf-8') + b'\0' + source).hexdigest()
    name = '_tucam_runtime_' + digest[:24]
    existing = sys.modules.get(name)
    if existing is not None:
        if getattr(existing, '_runtime_source_hash', None) != digest:
            raise RuntimeError('Controller runtime module identity mismatch')
        return existing, path, digest
    spec = importlib.util.spec_from_file_location(name, str(path))
    if spec is None:
        raise RuntimeError(f'Cannot load controller source: {path}')
    module = importlib.util.module_from_spec(spec)
    sys.modules[name] = module
    try:
        # exec_module may still load a stale .pyc when size/mtime are unchanged.
        exec(compile(source, str(path), 'exec'), module.__dict__)
        if not callable(getattr(module, 'TucamController', None)):
            raise RuntimeError('Controller source does not define TucamController')
        module._runtime_source_hash = digest
    except BaseException:
        if sys.modules.get(name) is module:
            del sys.modules[name]
        raise
    return module, path, digest


def _load_sdk(folder):
    """Load matching SDK bytes without reusing a module from another folder."""
    path = (folder / 'TUCam_app.py').resolve(strict=True)
    source = path.read_bytes()
    digest = hashlib.sha256(str(path).encode('utf-8') + b'\0' + source).hexdigest()
    name = '_tucam_app_sdk_' + digest[:24]
    if name in sys.modules:
        return sys.modules[name]
    spec = importlib.util.spec_from_file_location(name, str(path))
    module = importlib.util.module_from_spec(spec)
    sys.modules[name] = module
    try:
        exec(compile(source, str(path), 'exec'), module.__dict__)
    except BaseException:
        sys.modules.pop(name, None)
        raise
    return module


def _check_sdk(sdk, folder):
    filename = getattr(sdk, '__file__', None)
    if filename is not None and Path(filename).resolve() != (folder / 'TUCam_app.py').resolve():
        raise RuntimeError(f'Cached SDK comes from another folder: {filename}')
    function = getattr(sdk, 'TUCAM_Buf_WaitForFrame', None)
    if function is not None and hasattr(function, 'restype'):
        if function.restype is not ctypes.c_uint32:
            raise RuntimeError('Cached SDK has an old status ABI; its restype is not uint32')
        if getattr(function, '_flags_', 0) & getattr(ctypes, '_FUNCFLAG_HRESULT', 2):
            raise RuntimeError('Cached SDK still uses OleDLL HRESULT conversion')


def create_controller(controller_path, previous=None, sdk_module=None):
    """Return a fresh controller; refuse to replace an active/unclean object.

    Tests may inject FakeSDK. Real callers reuse the previous object's SDK or
    the canonical SDK module, whose path and ctypes status ABI are checked.
    """
    with _lock:
        _require_idle(previous)
        module, path, digest = _load_source(controller_path)
        sdk = sdk_module if sdk_module is not None else getattr(previous, 'sdk', None)
        if sdk is None:
            sdk = _load_sdk(path.parent)
        _check_sdk(sdk, path.parent)
        if previous is not None:
            # Recheck immediately before cleanup; never stop an active sequence.
            _require_idle(previous)
            cleanup = getattr(previous, 'disconnect_camera', None)
            if not callable(cleanup) or cleanup() is not True:
                raise RuntimeError('Previous controller cleanup was not confirmed; new connection refused')
        controller = module.TucamController(sdk_module=sdk)
        controller._runtime_source_path = str(path)
        controller._runtime_source_hash = digest
        controller._runtime_module_name = module.__name__
        logger = getattr(controller, '_log', None)
        if callable(logger):
            logger(f'[Runtime] module={module.__name__}; sha256={digest}; source={path}')
        return controller


def get_error_detail(controller):
    """Read an error through Python getattr, including older controller objects."""
    try:
        getter = getattr(controller, 'get_last_error', None)
        if callable(getter):
            value = getter()
            if value:
                return str(value)
    except Exception:
        pass
    value = getattr(controller, 'last_error', None)
    if value:
        return str(value)
    try:
        log = Path(controller.log_path)
        with log.open('rb') as stream:
            stream.seek(max(0, log.stat().st_size - 16384))
            lines = stream.read().decode('utf-8', errors='replace').splitlines()
        for line in reversed(lines):
            if '[Connect failed]' in line:
                return line.split('[Connect failed]', 1)[1].strip()
    except Exception:
        pass
    return 'Connection did not complete; inspect tucam_debug.log for the SDK status.'
