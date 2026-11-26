using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using TUCAMERA;

namespace ImageProcessingAdjustment.Module
{
    public class HelperTrigger
    {
        public static int PID_FL_20BW = 0xE40D;

        public static int PID_MICHROME_5 = 0xEC07;
        public static int PID_MICHROME_6 = 0xEC09;
        public static int PID_MICHROME_16 = 0xEC0E;
        public static int PID_MICHROME_20 = 0xEC0B;

        public static int PID_ARIES_16 = 0xE425;
        public static int PID_ARIES_16LT = 0xE424;

        public static int PID_DHYANA_95V2 = 0xE40F;
        public static int PID_DHYANA_201D = 0xE007;
        public static int PID_DHYANA_401D = 0xE005;
        public static int PID_DHYANA_400DC = 0xEC03;
        public static int PID_DHYANA_D4040 = 0xE40E;

        public static int PID_DHYANA_400BSIV2 = 0xE402;
        public static int PID_DHYANA_400BSIV3_1 = 0xE419;
        public static int PID_DHYANA_400BSIV3_2 = 0xE420;
        class ParameterOutput
        {
            public int kind;
            public int edgeMode;
            public int delayTime;
            public int widthTime;
        };

        int m_vid;  // The camera vendor id
        int m_pid;  // The camera product id
        int m_bcd;  // The camera bcd value

        bool m_supportedTrigIn;               // Is support trigger input
        bool m_supportedTrigOut;              // Is support trigger output
        List<string> m_modeNames = new List<string>();             // Trigger input mode name list
        List<int>    m_modeValues= new List<int>();            // Trigger input mode value list
        List<string> m_portNames = new List<string>();             // Trigger output port name list
        List<string> m_kindNames = new List<string>();             // Trigger output kind name list
        List<int> m_kindValues = new List<int>();               // Trigger output kind value list
        List<ParameterOutput> m_outputPorts;  // Trigger output port paramter group list

        TUCAM_OPEN m_opCam;         // The opened camera handle parameter
        TUCAM_TRGOUT_ATTR m_trigOut;
        TUCAM_TRIGGER_ATTR m_trigIn;

        public HelperTrigger(TUCAM_OPEN opCam)
        {
            m_opCam = opCam;
            m_pid = 0;
            m_vid = 0;
            m_bcd = 0;
            m_supportedTrigIn = false;
            m_supportedTrigOut = false;

            UpdateCameraIdValue();
            InitTriggerInput();
            InitTriggerOutput();
        }

        public int GetTriggerModeIndex()
        {
            int count = (int)m_modeValues.Count();

            for (int i = 0; i < count; ++i)
            {
                if (m_trigIn.nTgrMode == m_modeValues.ElementAt(i))
                {
                    return i;
                }
            }
            return 0;
        }
        public int GetTriggerKindIndex()
        {
            int count = (int)m_kindValues.Count();

            for (int i = 0; i < count; ++i)
            {
                if (m_trigOut.nTgrOutMode == m_kindValues.ElementAt(i))
                {
                    return i;
                }
            }
            return 0;
        }

        public void SetTriggerMode(int index = 0)
        {
            if (index < 0 || index >= m_modeValues.Count())
            {
                return;
            }

            m_trigIn.nTgrMode = m_modeValues.ElementAt(index);
            if ((int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_SYNCHRONOUS == m_trigIn.nTgrMode)
            {
                m_trigIn.nExpMode = (int)TUCAM_TRIGGER_EXP.TUCTE_WIDTH;
            }

            if (IsAries16())
            {
                int value = 0;
                TUCamera.TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_SHUTTER, ref value);
                m_trigIn.nExpMode = (0 == value) ? (int)TUCAM_TRIGGER_EXP.TUCTE_EXPTM : m_trigIn.nExpMode;
            }

            TUCamera.TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);

        }
        public void SetDelayTime(int delayTime = 0)
        {
            m_trigIn.nDelayTm = delayTime;
            TUCamera.TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);
        }
        public void SetFramesPerSignal(int frames = 1)
        {
            m_trigIn.nFrames = frames;
            TUCamera.TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);
        }
        public void SetEdgeMode(int value = (int)TUCAM_TRIGGER_EDGE.TUCTD_RISING)
        {
            m_trigIn.nEdgeMode = value;
            TUCamera.TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);
        }
        public void SetExposureMode(int value = (int)TUCAM_TRIGGER_EXP.TUCTE_EXPTM)
        {
            m_trigIn.nExpMode = value;
            TUCamera.TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, m_trigIn);
        }

        public bool EnabledEdgeMode()
        {
            if (!SupportedTriggerInput())
            {
                return false;
            }

            if ((int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE == m_trigIn.nTgrMode || (int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_SOFTWARE == m_trigIn.nTgrMode)
            {
                return false;
            }

            return true;
        }
        public bool EnabledDelayTime()
        {
            if (!SupportedTriggerInput())
            {
                return false;
            }

            if ((int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE == m_trigIn.nTgrMode || (int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_GLOBAL == m_trigIn.nTgrMode)
            {
                return false;
            }

            if ((int)TUCAM_TRIGGER_SOFTWARE.TUCTS_TIMED != m_trigIn.nExpMode)
            {
                return false;
            }

            return true;
        }
        public bool EnabledExposureMode()
        {
            if (!SupportedTriggerInput())
            {
                return false;
            }

            if ((int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE == m_trigIn.nTgrMode || (int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_SOFTWARE == m_trigIn.nTgrMode || (int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_SYNCHRONOUS == m_trigIn.nTgrMode)
            {
                return false;
            }

            return true;
        }
        public bool EnabledSignalFilter()
        {
            if (!SupportedTriggerInput())
            {
                return false;
            }

            TUCAM_CAPA_ATTR attr;
            attr.nValDft = 0;
            attr.nValMin = 0;
            attr.nValMax = 0;
            attr.nValStep = 0;
            attr.idCapa = (int)TUCAM_IDCAPA.TUIDC_SIGNALFILTER;
            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, ref attr))
            {
                return false;
            }

            if ((int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE == m_trigIn.nTgrMode || (int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_SOFTWARE == m_trigIn.nTgrMode)
            {
                return false;
            }

            return true;
        }
        public bool EnabledFramesPerSignal()
        {
            if (!SupportedTriggerInput())
            {
                return false;
            }

            if (!IsDhyana400BSIV3() && !IsDhyana95V2New() && !IsDhyana401DNew() && !IsDhyana201DNew())
            {
                return false;
            }

            if ((int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE != m_trigIn.nTgrMode 
                && (int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_STANDARD != m_trigIn.nTgrMode 
                && (int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_STANDARD_NONOVERLAP != m_trigIn.nTgrMode)
            {
                return false;
            }

            if ((int)TUCAM_TRIGGER_SOFTWARE.TUCTS_TIMED != m_trigIn.nExpMode)
            {
                return false;
            }

            return true;
        }

        public void DoSoftwareTrigger()
        {
            TUCamera.TUCAM_Cap_DoSoftwareTrigger(m_opCam.hIdxTUCam);
        }

        public void SetPort(int value = 0)
        {
            if (value < 0 || value >= m_portNames.Count())
            {
                return;
            }

            m_trigOut.nTgrOutPort = value;
            m_trigOut.nWidth = m_outputPorts.ElementAt(value).widthTime;
            m_trigOut.nTgrOutMode = m_outputPorts.ElementAt(value).kind;
            m_trigOut.nDelayTm = m_outputPorts.ElementAt(value).delayTime;
            m_trigOut.nEdgeMode = m_outputPorts.ElementAt(value).edgeMode;

            TUCamera.TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
        }
        public void SetKind(int index = 0)
        {
            if (index < 0 || index >= m_kindValues.Count())
            {
                return;
            }

            m_trigOut.nTgrOutMode = m_kindValues.ElementAt(index);
            m_outputPorts.ElementAt(m_trigOut.nTgrOutPort).kind = m_trigOut.nTgrOutMode;
            TUCamera.TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
        }
        public void SetOutputDelayTime(int delayTime = 0)
        {
            m_trigOut.nDelayTm = delayTime;
            m_outputPorts.ElementAt(m_trigOut.nTgrOutPort).delayTime = delayTime;
            TUCamera.TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
        }
        public void SetOutputWidthTime(int widthTime = 0)
        {
            m_trigOut.nWidth = widthTime;
            m_outputPorts.ElementAt(m_trigOut.nTgrOutPort).widthTime = widthTime;
            TUCamera.TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
        }
        public void SetTriggerOutEdgeMode(int value = (int)TUCAM_TRIGGER_EDGE.TUCTD_RISING)
        {
            m_trigOut.nEdgeMode = value;
            m_outputPorts.ElementAt(m_trigOut.nTgrOutPort).edgeMode = value;
            TUCamera.TUCAM_Cap_SetTriggerOut(m_opCam.hIdxTUCam, m_trigOut);
        }

        public bool EnabledTriggerOutputEdgeMode()
        {
            if (!SupportedTriggerOutput())
            {
                return false;
            }

            if ((int)TUCAM_OUTPUTTRG_KIND.TUOPT_GND == m_trigOut.nTgrOutMode || (int)TUCAM_OUTPUTTRG_KIND.TUOPT_VCC == m_trigOut.nTgrOutMode)
            {
                return false;
            }

            return true;
        }
        public bool EnabledTriggerOutputDelayTime()
        {
            if (!SupportedTriggerOutput())
            {
                return false;
            }

            if ((int)TUCAM_OUTPUTTRG_KIND.TUOPT_GND == m_trigOut.nTgrOutMode || (int)TUCAM_OUTPUTTRG_KIND.TUOPT_VCC == m_trigOut.nTgrOutMode)
            {
                return false;
            }

            return true;
        }
        public bool EnabledTriggerOutputWidthTime()
        {
            if (!SupportedTriggerOutput())
            {
                return false;
            }

            if ((int)TUCAM_OUTPUTTRG_KIND.TUOPT_GND == m_trigOut.nTgrOutMode 
                || (int)TUCAM_OUTPUTTRG_KIND.TUOPT_VCC == m_trigOut.nTgrOutMode 
                || (int)TUCAM_OUTPUTTRG_KIND.TUOPT_EXPGLOBAL == m_trigOut.nTgrOutMode 
                || (int)TUCAM_OUTPUTTRG_KIND.TUOPT_TRIREADY == m_trigOut.nTgrOutMode)
            {
                return false;
            }

            return true;
        }

        public int GetTriggerModeValueByIndex(int index = 0)
        {
            return 0;
        }
        public int GetTriggerKindValueByIndex(int index = 0)
        {
            return 0;
        }

         public bool SupportedTriggerInput() { return m_supportedTrigIn; }
         public bool SupportedTriggerOutput() { return m_supportedTrigOut; }

         public void GetTriggerModeList(ref List<string> list) { list = m_modeNames; }
         public void GetTriggerOutputPortList(ref List<string> list) { list = m_portNames; }
         public void GetTriggerOutputKindList(ref List<string> list) { list = m_kindNames; }

         public TUCAM_TRIGGER_ATTR GetTriggerInput() { return m_trigIn; }
         public TUCAM_TRGOUT_ATTR GetTriggerOutput() { return m_trigOut; }


        bool IsFL20BW()
        {
            return (PID_FL_20BW == m_pid);
        }

        bool IsAries16()
        {
            return (PID_ARIES_16LT == m_pid || PID_ARIES_16 == m_pid);
        }

        bool IsDhyana95V2()
        {
            return (PID_DHYANA_95V2 == m_pid);
        }

        bool IsDhyana201D()
        {
            return (PID_DHYANA_201D == m_pid);
        }

        bool IsDhyana401D()
        {
            return (PID_DHYANA_401D == m_pid);
        }

        bool IsDhyana95V2New()
        {
            return (IsDhyana95V2() && m_bcd >= 0x2000);
        }

        bool IsDhyana201DNew()
        {
            return (IsDhyana201D() && m_bcd >= 0x2000);
        }

        bool IsDhyana401DNew()
        {
            return (IsDhyana401D() && m_bcd >= 0x2000);
        }

        bool IsDhyana400BSIV3()
        {
            return (PID_DHYANA_400BSIV3_1 == m_pid || PID_DHYANA_400BSIV3_2 == m_pid);
        }

        bool IsDhyana400BSIV2()
        {
            return (PID_DHYANA_400BSIV2 == m_pid);
        }

        bool IsDhyana400BSIV3New()
        {
            return (IsDhyana400BSIV3() && m_bcd >= 0x2000);
        }

        bool IsMIchromeSeries()
        {
            return (PID_MICHROME_5 == m_pid || PID_MICHROME_6 == m_pid || PID_MICHROME_16 == m_pid || PID_MICHROME_20 == m_pid);
        }

        void UpdateCameraIdValue()
        {
            TUCAM_VALUE_INFO valInfo;
            valInfo.nID = (int)TUCAM_IDINFO.TUIDI_VENDOR;
            valInfo.nTextSize = 0;
            valInfo.pText = IntPtr.Zero;
            valInfo.nValue = 0;

            // Get current camera vendor id
            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, ref valInfo))
            {
                m_vid = valInfo.nValue;
            }

            valInfo.nID = (int)TUCAM_IDINFO.TUIDI_PRODUCT;
            valInfo.nTextSize = 0;
            valInfo.pText = IntPtr.Zero;

            // Get current camera product id
            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, ref valInfo))
            {
                m_pid = valInfo.nValue;
            }

            valInfo.nID = (int)TUCAM_IDINFO.TUIDI_BCDDEVICE;
            valInfo.nTextSize = 0;
            valInfo.pText = IntPtr.Zero;

            // Get current camera bcd device value
            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, ref valInfo))
            {
                m_pid = valInfo.nValue;
            }
        }

        void InitTriggerInput()
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                m_supportedTrigIn = false;
            }

            var ret = TUCamera.TUCAM_Cap_GetTrigger(m_opCam.hIdxTUCam, ref m_trigIn);
            m_supportedTrigIn = (TUCAMRET.TUCAMRET_SUCCESS == ret) ? true : false;

            InitTriggerModeList();
        }

        void InitTriggerOutput()
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                m_supportedTrigOut = false;
            }

            var ret = TUCamera.TUCAM_Cap_GetTriggerOut(m_opCam.hIdxTUCam, ref m_trigOut);
            m_supportedTrigOut = (TUCAMRET.TUCAMRET_SUCCESS == ret) ? true : false;

            InitTriggerOutputPortList();
            InitTriggerOutputKindList();
        }

        void InitTriggerModeList()
        {
          if (!m_supportedTrigIn)
            {
                return;
            }
            m_modeNames = new List<string>();
            m_modeValues = new List<int>();

            m_modeNames.Clear();
            m_modeValues.Clear();

            // Support sequence mode
            m_modeNames.Add("Off");
            m_modeValues.Add((int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE);

            // Support software trigger mode
            m_modeNames.Add("Software Trigger");
            m_modeValues.Add((int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_SOFTWARE);

            // Support standard trigger mode
            m_modeNames.Add("Standard");
            m_modeValues.Add((int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_STANDARD);

            if (IsAries16() || IsDhyana400BSIV3New() || IsDhyana201DNew() || IsDhyana401DNew())
            {
                // Support standard(Non-Overlap) trigger mode
                m_modeNames.Add("Standard(Non-Overlap)");
                m_modeValues.Add((int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_STANDARD_NONOVERLAP);
            }

            if (IsDhyana95V2() || IsDhyana400BSIV3())
            {
                // Support synchronization trigger mode
                m_modeNames.Add("Synchronization");
                m_modeValues.Add((int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_SYNCHRONOUS);
            }

            if (IsDhyana95V2())
            {
                // Support global trigger mode
                m_modeNames.Add("Global");
                m_modeValues.Add((int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_GLOBAL);
            }
        }

        void InitTriggerOutputPortList()
        {
            if (!m_supportedTrigOut)
            {
                return;
            }
            m_portNames = new List<string>();
            m_outputPorts = new List<ParameterOutput>();
            int portCount = 3;
            m_portNames.Clear();
            m_outputPorts.Clear();

            if (IsDhyana201D() || IsDhyana401D() || IsFL20BW())
            {
                portCount = 2;
            }
            else if (IsMIchromeSeries())
            {
                portCount = 1;
            }

            for (int i = 0; i < portCount; ++i)
            {
                var text = i +"";
                m_portNames.Add(text);

                ParameterOutput param = new ParameterOutput();
                param.kind = (int)TUCAM_OUTPUTTRG_KIND.TUOPT_READEND;
                param.edgeMode = 0;
                param.delayTime = 0;
                param.widthTime = 5000;

                m_outputPorts.Add(param);
            }

            if (portCount > 1)
            {
                m_outputPorts.ElementAt(1).kind = (int)TUCAM_OUTPUTTRG_KIND.TUOPT_EXPGLOBAL;//todo
            }

            if (portCount > 2)
            {
                m_outputPorts.ElementAt(2).kind = (int)TUCAM_OUTPUTTRG_KIND.TUOPT_EXPSTART;
            }

            SetPort(0);
        }

        void InitTriggerOutputKindList()
        {
            if (!m_supportedTrigOut)
            {
                return;
            }
            m_kindNames = new List<string>();
            m_kindValues = new List<int>();

            m_kindNames.Clear();
            m_kindValues.Clear();

            if (IsFL20BW() && !IsDhyana201DNew() && !IsDhyana401DNew())
            {
                return;
            }

            // Support exposure start
            m_kindNames.Add("Exposure Start");
            m_kindValues.Add((int)TUCAM_OUTPUTTRG_KIND.TUOPT_EXPSTART);

            // Support readout end
            m_kindNames.Add("Readout End");
            m_kindValues.Add((int)TUCAM_OUTPUTTRG_KIND.TUOPT_READEND);

            // Support global exposure
            m_kindNames.Add("Global Exposure");
            m_kindValues.Add((int)TUCAM_OUTPUTTRG_KIND.TUOPT_EXPGLOBAL);

            // Support trigger ready
            m_kindNames.Add("Trigger Ready");
            m_kindValues.Add((int)TUCAM_OUTPUTTRG_KIND.TUOPT_TRIREADY);

            // Support low
            m_kindNames.Add("Low");
            m_kindValues.Add((int)TUCAM_OUTPUTTRG_KIND.TUOPT_GND);

            // Support high
            m_kindNames.Add("High");
            m_kindValues.Add((int)TUCAM_OUTPUTTRG_KIND.TUOPT_VCC);
        }
    }
}
