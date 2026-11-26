/*
 * Note: Before getting started, Tucsen recommends reading the "Programmer's Guide" topic
 * in the C/C++ API documentation.
 *   
 * This class simply encapsulates some API interfaces for reference only.You can also directly 
 * call the camera interface to access the camera.
*/
using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using TUCAMERA;

namespace StreamSaving.Module
{
    public partial class HelperCamera
    {
        public HelperCamera()
        {
            m_helperFps = new HelperFps();
        }

        public const int USER = 0X500;
        public const int CAMERA_OPEN = USER + 1;
        public const int CAMERA_CLOSE = USER + 2;
        public const int CAPTURE_START = USER + 3;
        public const int CAPTURE_STOP = USER + 4;
        public const int UPDATE_PANEL_DRAW = USER + 5;
        public const int SAVE_STOP = USER + 6;



        public static List<IntPtr> s_handles = new List<IntPtr>();
        static bool s_initialized = false;                         // has it been initialized
        static TUCAM_INIT s_itApi;                                 // initialized camera api object


        public TUCAM_OPEN m_opCam;                                 // the opened camera handle parameter
        public TUCAM_FRAME m_frame;                                // the camera frame data object
        TUCAM_ROI_ATTR m_roiAttr;


        bool m_isCapturing;                                        // is waitting for frame data
        Thread m_threadWait;                                       // the wait for frame thread object

        HelperFps m_helperFps;                                     // the fps helper object
        HelperDraw m_helperDraw;                                   // the draw helper object
        HelperImageSave m_helperSave;                              // the image save helper object

        public void UninitApi()
        {
            if (s_initialized)
            {
                TUCamera.TUCAM_Api_Uninit();
                s_initialized = false;
            }
        }

        public static int GetNumberCameras()
        {
            return (int)s_handles.Count();        
        }

        public static int InitApi(IntPtr path, int timeout = 1000)
        {
            if (s_initialized)
            {
                return (int)s_itApi.uiCamCount;
            }

            s_itApi.pstrConfigPath = path;
            s_itApi.uiCamCount = 0;

            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Api_Init(ref s_itApi, 1000))
            {
                s_handles.Clear();
                for (UInt32 i = 0; i < s_itApi.uiCamCount; i++)
                {
                    s_handles.Insert((int)i,IntPtr.Zero);
                }
            }

            return (int)s_itApi.uiCamCount;;
        }
       
        public static void GetInfoEx(int index, int infoId, ref string info)
        {
            info = "";
            if (index < 0 || index > (int) s_itApi.uiCamCount)
            {
                return;
            }

            TUCAM_VALUE_INFO valInfo;
            valInfo.nID = infoId;
            valInfo.nValue = 0;
            valInfo.nTextSize = 0;
            valInfo.pText = IntPtr.Zero;

            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Dev_GetInfoEx((uint)index, ref valInfo))
            {
                info = Marshal.PtrToStringAnsi(valInfo.pText);
            }
        }

        public void Close()
        {
            StopCapturing();
            TUCamera.TUCAM_Draw_Uninit(m_opCam.hIdxTUCam);
            TUCamera.TUCAM_Dev_Close(m_opCam.hIdxTUCam);

            m_opCam.uiIdxOpen = 0;
            m_opCam.hIdxTUCam = IntPtr.Zero;

            m_helperDraw = null;
            m_helperSave = null;
        }

        public bool IsOpened()
        {
            return (IntPtr.Zero == m_opCam.hIdxTUCam)?  false : true;
        }

        public bool OpenByIndex(int index = 0, bool usedStreamSave = false)
        {
            if (IntPtr.Zero != m_opCam.hIdxTUCam)
            {
                return false;
            }

            m_opCam.uiIdxOpen = (uint)index;
            TUCAMRET ret = TUCamera.TUCAM_Dev_Open(ref m_opCam);

            return TUCAMRET.TUCAMRET_SUCCESS == ret? true : false; 
        }


        public void ReadSN(ref string value)
        {
            value = "";

            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return;
            }

            IntPtr sn = Marshal.AllocHGlobal(64);
            TUCAM_REG_RW regRW;
            regRW.nRegType = (int)TUREG_FORMATS.TUREG_SN;
            regRW.pBuf = sn;
            regRW.nBufSize = 64;

            TUCAMRET ret = TUCamera.TUCAM_Reg_Read(m_opCam.hIdxTUCam, regRW);
            if (TUCAMRET.TUCAMRET_SUCCESS != ret)
            {
                Console.WriteLine("read sn error :%X", ret);
            }
            value = Marshal.PtrToStringAnsi(sn);

        }

        public void GetInfo(int infoId, ref string info)
        {
            info = "";

            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return;
            }

            TUCAM_VALUE_INFO valInfo;
            valInfo.nID = infoId;
            valInfo.nTextSize = 0;
            valInfo.pText = IntPtr.Zero;
            valInfo.nValue = 0;

            TUCAMRET ret = TUCamera.TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, ref valInfo);
            if (TUCAMRET.TUCAMRET_SUCCESS != ret)
            {
                Console.WriteLine("error code :%X", ret);
                return;
            }

            if ((int)TUCAM_IDINFO.TUIDI_VERSION_FRMW == valInfo.nID && 0 != valInfo.nValue)
            {
                info = String.Format("{0:X}", valInfo.nValue);
                return;
            }

            info = (IntPtr.Zero != valInfo.pText) ? Marshal.PtrToStringAnsi(valInfo.pText) : "";

        }

        public void GetInterfaceType(ref string type, ref string model)
        {
            type = "";
            model = "";

            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return;
            }

            TUCAM_VALUE_INFO valInfo;
            valInfo.nID = (int)TUCAM_IDINFO.TUIDI_BUS;
            valInfo.nTextSize = 0;
            valInfo.pText = IntPtr.Zero;
            valInfo.nValue = 0;

            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, ref valInfo))
            {
                return;
            }

            if (0x03 == valInfo.nValue)
            {
                type = "CameraLink";
                model = "FireBird";

                return;
            }
            else if (0x04 == valInfo.nValue)
            {
                type = "CameraLink";
                model = "Euresys";

                return;
            }

            type = "USB";

            int maskValue = (valInfo.nValue >> 8);
            if (2 == maskValue)
            {
                model = "2.0";
            }
            else if (3 == maskValue)
            {
                model = "3.0";
            }
        }

        public int GetInfoValue(int infoId)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return 0;
            }

            TUCAM_VALUE_INFO valInfo;
            valInfo.nID = infoId;
            valInfo.nTextSize = 0;
            valInfo.pText = IntPtr.Zero;
            valInfo.nValue = 0;

            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, ref valInfo))
            {
                return 0;
            }
            return valInfo.nValue ;
        }


        #region SET CAPA
        public int GetCapaValue(int capaId)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return 0;
            }

            int value = 0;
            TUCamera.TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, capaId, ref value);
            return value;
        }

        public bool SetCapaValue(int capaId, int value)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            TUCAMRET ret = TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, capaId, value);

            return TUCAMRET.TUCAMRET_SUCCESS == ret? true : false;
        }

        public bool GetCapaDefaultValue(int capaId, ref int value)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            TUCAM_CAPA_ATTR attrCapa;
            attrCapa.idCapa = capaId;
            attrCapa.nValDft = 0;
            attrCapa.nValMin = 0;
            attrCapa.nValMax = 0;
            attrCapa.nValStep = 0;

            TUCAMRET ret = TUCamera.TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, ref attrCapa);
            value = attrCapa.nValDft;

            return TUCAMRET.TUCAMRET_SUCCESS == ret? true: false;
        }

        public bool GetCapaRange(int capaId, ref int minValue, ref int maxValue, ref int step)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            TUCAM_CAPA_ATTR attrCapa;
            attrCapa.idCapa = capaId;
            attrCapa.nValDft = 0;
            attrCapa.nValMin = 0;
            attrCapa.nValMax = 0;
            attrCapa.nValStep = 0;

            TUCAMRET ret = TUCamera.TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, ref attrCapa);
            minValue = attrCapa.nValMin;
            maxValue = attrCapa.nValMax;
            step = attrCapa.nValStep;

            return TUCAMRET.TUCAMRET_SUCCESS == ret ? true : false;
        }
        public bool GetCapaValueText(int capaId, ref string text, int index = 0)
        {
            text = "";
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            IntPtr textPtr = Marshal.AllocHGlobal(64);
            TUCAM_VALUE_TEXT valText;

            valText.nID = capaId;
            valText.nTextSize = 64;
            valText.dbValue = index;
            valText.pText = textPtr;

            TUCAMRET ret = TUCamera.TUCAM_Capa_GetValueText(m_opCam.hIdxTUCam, ref valText);
            text = Marshal.PtrToStringAnsi(textPtr);

            return TUCAMRET.TUCAMRET_SUCCESS == ret ? true : false;
        }
        #endregion


        #region set prop
        public double GetPropValue(int propId, int channel = 0)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return 0.0;
            }

            double value = 0.0;

            TUCamera.TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, propId, ref value, channel);
            return value;
        }
        public bool SetPropValue(int propId, double value,  int channel = 0)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            TUCAMRET ret = TUCamera.TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, propId, value, channel);
            return TUCAMRET.TUCAMRET_SUCCESS == ret ? true : false;
        }
        public bool GetPropDefaultValue(int propId, ref double value, int channel = 0)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            TUCAM_PROP_ATTR attrProp;
            attrProp.idProp = propId;
            attrProp.nIdxChn = channel;
            attrProp.dbValDft = 0.0;
            attrProp.dbValMin = 0.0;
            attrProp.dbValMax = 0.0;
            attrProp.dbValStep = 0.0;

            TUCAMRET ret = TUCamera.TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, ref attrProp);
            value = attrProp.dbValDft;

            return TUCAMRET.TUCAMRET_SUCCESS == ret? true : false;
        }
        public bool GetPropRange(int propId, ref double minValue, ref double maxValue, ref double step, int channel = 0)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            TUCAM_PROP_ATTR attrProp;
            attrProp.idProp = propId;
            attrProp.nIdxChn = channel;
            attrProp.dbValDft = 0.0;
            attrProp.dbValMin = 0.0;
            attrProp.dbValMax = 0.0;
            attrProp.dbValStep = 0.0;

            TUCAMRET ret = TUCamera.TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, ref attrProp);
            minValue = attrProp.dbValMin;
            maxValue = attrProp.dbValMax;
            step = attrProp.dbValStep;

            return TUCAMRET.TUCAMRET_SUCCESS == ret ? true : false; ;
        }
        public bool GetPropValueText(int propId, ref string text, int index = 0, int channel = 0)
        {
            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            TUCAM_VALUE_TEXT valText;
            valText.nID = propId;
            valText.nTextSize = 64;
            valText.dbValue = index;

            IntPtr textPtr = Marshal.AllocHGlobal(64);
            valText.pText = textPtr;

            TUCAMRET ret = TUCamera.TUCAM_Prop_GetValueText(m_opCam.hIdxTUCam, ref valText, channel);
            text = Marshal.PtrToStringAnsi(textPtr);

            return TUCAMRET.TUCAMRET_SUCCESS == ret? true : false;
        }
        #endregion


        public int GetColorTemperatureByChannelGain(int red, int green, int blue)
        {

            if (IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return 0;
            }
            int value = 0;
        
            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Index_GetColorTemperature(m_opCam.hIdxTUCam, red, green, blue, ref value))
            {
                return value;
            }
            return 0;
        }


        #region set roi
        public void GetROI(ref TUCAM_ROI_ATTR roiAttr)
        {
            TUCamera.TUCAM_Cap_GetROI(m_opCam.hIdxTUCam, ref roiAttr);
        }
        public void SetROI(TUCAM_ROI_ATTR roiAttr)
        {
            TUCamera.TUCAM_Cap_SetROI(m_opCam.hIdxTUCam, roiAttr);
        }
        #endregion


        #region Trigger
        public void GetTrigger(ref TUCAM_TRIGGER_ATTR trigIn)
        {
            TUCamera.TUCAM_Cap_GetTrigger(m_opCam.hIdxTUCam, ref trigIn);
        }
        public void SetTrigger(TUCAM_TRIGGER_ATTR trigIn)
        {
            TUCamera.TUCAM_Cap_SetTrigger(m_opCam.hIdxTUCam, trigIn); 
        }
        #endregion


        public void StopCapturing()
        {
            if (null == m_threadWait || IntPtr.Zero == m_opCam.hIdxTUCam || !IsCapturing())
            {
                return;
            }

            //Quit the capturing thread
            m_isCapturing = false;
            TUCamera.TUCAM_Buf_AbortWait(m_opCam.hIdxTUCam);

            m_threadWait.Join();
            m_threadWait = null;

            //Stop the capture
            TUCamera.TUCAM_Cap_Stop(m_opCam.hIdxTUCam);

            // 3.Release the memory resources after stop the capture
            TUCamera.TUCAM_Buf_Release(m_opCam.hIdxTUCam);

        }

        public bool StartCapturing()
        {
            if (null != m_threadWait || IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            //1、Alloc buffer before start the capture
            m_frame.uiRsdSize = 1;
            m_frame.ucFormatGet = (byte)TUFRM_FORMATS.TUFRM_FMT_USUAl;
            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Buf_Alloc(m_opCam.hIdxTUCam, ref m_frame))
            {
                return false;
            }

            //2、Get current Trigger mode
            TUCAM_TRIGGER_ATTR triAttr;
            triAttr.nTgrMode = (int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE;
            triAttr.nFrames = 1;
            triAttr.nExpMode = 0;
            triAttr.nEdgeMode = 0;
            triAttr.nDelayTm = 0;
            triAttr.nBufFrames = 1;

            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Cap_GetTrigger(m_opCam.hIdxTUCam, ref triAttr))
            {
                triAttr.nTgrMode = (int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE;
            }

            //3、Start capture by sequence mode
            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Cap_Start(m_opCam.hIdxTUCam,(uint) triAttr.nTgrMode))
            {
                TUCamera.TUCAM_Buf_Release(m_opCam.hIdxTUCam);
                return false;
            }

            //4、Start capturing thread
            m_isCapturing = true;
            m_helperFps.Reset();
            m_threadWait = new Thread(new ThreadStart(runWaitting));
            m_threadWait.Start();
            return true;
        }


        public bool GetCallbackRawData(ref TUCAM_RAWIMG_HEADER pFrame)
        {
            var ret = TUCamera.TUCAM_Buf_GetData(m_opCam.hIdxTUCam, ref pFrame);
            return ret == TUCAMRET.TUCAMRET_SUCCESS ? true : false ;
        }

        public void RegisterCallbackRawData(TUCamera.BUFFER_CALLBACK cbBuffer, IntPtr contex)
        {
            TUCamera.TUCAM_Buf_DataCallBack(m_opCam.hIdxTUCam, cbBuffer, contex);
        }

        public int GetFrameWidth()
        { 
            if (IsCapturing())
                return m_frame.usWidth;

            int width = GetInfoValue((int)TUCAM_IDINFO.TUIDI_CURRENT_WIDTH);

            TUCAM_ROI_ATTR roiAttr;
            roiAttr.nWidth = 0;
            roiAttr.nHeight = 0;
            roiAttr.bEnable = false;
            roiAttr.nHOffset = 0;
            roiAttr.nVOffset = 0;
            GetROI(ref roiAttr);

            return roiAttr.bEnable ? roiAttr.nWidth : width;
        }
        public int GetFrameHeight() 
        {
            if (IsCapturing())
                return m_frame.usHeight;

            int height = GetInfoValue((int)TUCAM_IDINFO.TUIDI_CURRENT_HEIGHT);

            TUCAM_ROI_ATTR roiAttr;
            roiAttr.nWidth = 0;
            roiAttr.nHeight = 0;
            roiAttr.bEnable = false;
            roiAttr.nHOffset = 0;
            roiAttr.nVOffset = 0;
            GetROI(ref roiAttr);

            return roiAttr.bEnable ? roiAttr.nHeight : height;
        }
        public int GetFrameElemBytes() { return m_frame.ucElemBytes; }
        public int GetFrameChannels() { return m_frame.ucChannels; }
        public int GetFrameBytes()
        {
            if (m_isCapturing)
            {
                return (int)(m_frame.uiImgSize + m_frame.usHeader);
            }

            int width = GetInfoValue((int)TUCAM_IDINFO.TUIDI_CURRENT_WIDTH);
            int height = GetInfoValue((int)TUCAM_IDINFO.TUIDI_CURRENT_HEIGHT);
            int channels = GetInfoValue((int)TUCAM_IDINFO.TUIDI_CAMERA_CHANNELS);

            // Get the current depth
            int depth = 0;
            int elemByte = 1;
            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_BITOFDEPTH, ref depth))
            {
                elemByte = (8 == depth) ? 1 : 2;
            }

            GetROI(ref m_roiAttr);

            int frameBytes = 0;
            if (m_roiAttr.bEnable)
            {
                // Calculate frame bytes based on ROI region
                frameBytes = m_roiAttr.nWidth * m_roiAttr.nHeight * elemByte * channels + 1024;
            }
            else
            {
                // Calculate frame bytes based on full region
                frameBytes = width * height * elemByte * channels + 1024;
            }
            return frameBytes;
        }

        void runWaitting()
        {
            while(m_isCapturing)
            {
                //Grab frame data
                if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Buf_WaitForFrame(m_opCam.hIdxTUCam, ref m_frame))
                {
                    m_helperFps.UpdateFrameRate(false);
                    continue;
                }

                m_helperFps.UpdateFrameRate(true);

                //Drawing the frame
                if (null != m_helperDraw)
                {
                    m_helperDraw.DrawingFrame(m_frame);
                }

                //Saving the frame
                //SaveImage(m_frame);
            }
        }

        void SaveImage(TUCAM_FRAME frame)
        {
            if (null == m_helperSave || !m_helperSave.isSaving())
            {
                return;
            }

            if (!m_helperSave.savingFrame(frame))
            {
                return;
            }
        }


        #region inline
        public bool IsCapturing() { return m_isCapturing; }
        public  TUCAM_OPEN GetHandleParameter() { return m_opCam; }
        public double GetDrawingFrameRate() { return m_helperFps.GetFps(); }
        public void SetHelperDrawPointer(HelperDraw helperDraw) { m_helperDraw = helperDraw; }
        public void SetHelperSavePointer(HelperImageSave helperSave) { m_helperSave = helperSave; }

        #endregion
    }
}
