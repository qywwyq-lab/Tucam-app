using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using TUCAMERA;

namespace RollingScan.Module
{
    public partial class HelperRollingScan
    {
        public enum ROLLING_SCAN_MODE : int
        {
            OFF = 0,
            LINE_TIME_DELAY = 1,
            SLIT_HEIGHT = 2,
        };

        bool m_supportedScan;

        int m_slitHeight;
        int m_lineTimeDelay;
        int m_rollingScanMode;
        int m_readoutDirection;
        int m_readoutDirectionReset;

        double m_lineIntervalTime;
        TUCAM_OPEN m_opCam;         // The opened camera handle parameter
        TUCAM_CAPA_ATTR m_lineTimeAttr;
        TUCAM_CAPA_ATTR m_slitHeightAttr;

        public HelperRollingScan(TUCAM_OPEN opCam)
        {
            this.m_opCam = opCam;
        }
        public bool SupportedRollingScan() { return m_supportedScan; }
        public int GetSlitHeight() { return m_slitHeight; }
        public int GetLineTimeDelay() { return m_lineTimeDelay; }
        public int GetRollingScanMode() { return m_rollingScanMode; }
        public int GetReadoutDirection() { return m_readoutDirection; }
        public int GetReadoutDirectionReset() { return m_readoutDirectionReset; }

        double GetLineIntervalTime() { return m_lineIntervalTime; }

        public TUCAM_CAPA_ATTR GetSlitHeightAttr() { return m_slitHeightAttr; }
        public TUCAM_CAPA_ATTR GetLineTimeDelayAttr() { return m_lineTimeAttr; }

        public void GetRollingScanModeList(ref List<string> list)
        {
            GetCapaTextList((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANMODE, ref list);
        }

        public void GetReadoutDirectionList(ref List<string> list)
        {
            GetCapaTextList((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANDIR, ref list);
        }
        public void GetReadoutDirectionResetList(ref List<string> list)
        {
            GetCapaTextList((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANRESET, ref list);
        }

        public void SetRollingScanMode(int value = 0)
        {
            m_rollingScanMode = value;
            TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANMODE, value);

            switch (value)
            {
                case (int)ROLLING_SCAN_MODE.OFF:
                    TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANLTD, 0);
                    m_lineTimeDelay = 0;
                    m_slitHeight = 1;
                    break;

                case (int)ROLLING_SCAN_MODE.LINE_TIME_DELAY:
                    SetLineTimeDelay(m_lineTimeDelay);
                    TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);

                    m_slitHeight = ConvertLineTimeDelayToSlitHeight(m_lineTimeDelay);
                    m_slitHeight = Math.Min(Math.Max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);
                    break;

                case (int)ROLLING_SCAN_MODE.SLIT_HEIGHT:
                    UpdateSlitHeightRange();
                    TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANSLIT, m_slitHeight);

                    m_lineTimeDelay = ConvertLineTimeDelayToSlitHeight(m_slitHeight);
                    m_lineTimeDelay = Math.Min(Math.Max(m_lineTimeDelay, m_lineTimeAttr.nValMin), m_lineTimeAttr.nValMax);
                    TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);
                    break;

                default:
                    break;
            }
        }

        void SetSlitHeight(int value)
        {
            if ((int)ROLLING_SCAN_MODE.OFF == m_rollingScanMode || m_slitHeight == value)
            {
                return;
            }

            m_slitHeight = value;

            if (0x02 == m_slitHeight)
            {
                m_slitHeight = ((value + 1) >> 1) << 1;
            }

            m_slitHeight = Math.Min(Math.Max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);
            TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANSLIT, m_slitHeight);

            m_lineTimeDelay = ConvertLineTimeDelayToSlitHeight(m_slitHeight / m_slitHeightAttr.nValStep);
            m_lineTimeDelay = Math.Min(Math.Max(m_lineTimeDelay, m_lineTimeAttr.nValMin), m_lineTimeAttr.nValMax);
            TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);

            m_lineIntervalTime = CalculateLineIntervalTime(m_lineTimeDelay);
        }

        void SetLineTimeDelay(int value)
        {
            if (value == 0 && (int)ROLLING_SCAN_MODE.OFF != m_rollingScanMode)
            {
                value = 1;
            }

            if (value == m_lineTimeDelay)
            {
                return;
            }

            m_lineTimeDelay = value;
            m_lineTimeDelay = Math.Min(Math.Max(m_lineTimeDelay, m_lineTimeAttr.nValMin), m_lineTimeAttr.nValMax);

            TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);

            m_slitHeight = ConvertLineTimeDelayToSlitHeight(m_lineTimeDelay);
            m_slitHeight = Math.Min(Math.Max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);

            m_lineIntervalTime = CalculateLineIntervalTime(m_lineTimeDelay);
        }

        void SetReadoutDirection(int dir)
        {
            if (dir == m_readoutDirection)
            {
                return;
            }

            m_readoutDirection = dir;
            TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANDIR, m_readoutDirection);
        }

        void SetReadoutDirectionReset(int value)
        {
            if (value == m_readoutDirectionReset)
            {
                return;
            }

            m_readoutDirectionReset = value;
            TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANRESET, m_readoutDirectionReset);
        }

        void SetDefaultRollingScan()
        {
            if (!SupportedRollingScan())
            {
                return;
            }

            int scanMode = GetCapaDefaultValue((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANMODE);
            m_lineTimeDelay = GetCapaDefaultValue((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANLTD);
            m_slitHeight = GetCapaDefaultValue((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANSLIT);

            m_rollingScanMode = -1;
            SetRollingScanMode(scanMode);

            if ((int)ROLLING_SCAN_MODE.OFF == scanMode)
            {
                m_lineTimeDelay = GetCapaDefaultValue((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANLTD);
                m_slitHeight = GetCapaDefaultValue((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANSLIT);
            }

            SetReadoutDirection(GetCapaDefaultValue((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANDIR));
            SetReadoutDirectionReset(GetCapaDefaultValue((int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANRESET));
        }

        void InitRollingScan()
        {
            if (null == m_opCam.hIdxTUCam)
            {
                m_supportedScan = false;
            }

            int mode = 0;
            var ret = TUCamera.TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANMODE, ref mode);
            m_supportedScan = (TUCAMRET.TUCAMRET_SUCCESS == ret) ? true : false;

            m_lineTimeAttr.idCapa = (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANLTD;
            m_slitHeightAttr.idCapa = (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANSLIT;

            SetDefaultRollingScan();
        }
        void GetCapaTextList(int capaId, ref List<string>list)
        {
            TUCAM_CAPA_ATTR attrCapa;
            attrCapa.idCapa = capaId;
            attrCapa.nValDft = 0;
            attrCapa.nValMin = 0;
            attrCapa.nValMax = 0;
            attrCapa.nValStep = 0;
            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, ref attrCapa))
            {
                return;
            }

            TUCAM_VALUE_TEXT valText;
            IntPtr textPtr = Marshal.AllocHGlobal(64);
            valText.nTextSize = 64;
            valText.pText = textPtr;

            valText.nID = capaId;
            int count = attrCapa.nValMax - attrCapa.nValMin + 1;

            list.Clear();
            for (int i = 0; i<count; ++i)
            {
                valText.dbValue = i;
                TUCamera.TUCAM_Capa_GetValueText(m_opCam.hIdxTUCam, ref valText);                
                list.Add(Marshal.PtrToStringAnsi(valText.pText));
            }
        }

        int GetCapaDefaultValue(int capaId)
        {
            TUCAM_CAPA_ATTR capaAttr;
            capaAttr.idCapa = capaId;
            capaAttr.nValMin = 0;
            capaAttr.nValMax = 0;
            capaAttr.nValStep = 0;
            capaAttr.nValDft = 0;

            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, ref capaAttr))
            {
                return capaAttr.nValDft;
            }

             return 0;
        }

        int ConvertLineTimeDelayToSlitHeight(int value)
        {
            TUCAM_PROP_ATTR propAttr;
            propAttr.nIdxChn = 0;
            propAttr.idProp = (int)TUCAM_IDPROP.TUIDP_EXPOSURETM;
            propAttr.dbValDft = 0;
            propAttr.dbValMin = 0;
            propAttr.dbValMax = 0;
            propAttr.dbValStep = 0;
            TUCamera.TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, ref propAttr);

            double exposureTime = 0;
            TUCamera.TUCAM_Prop_GetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDPROP.TUIDP_EXPOSURETM, ref exposureTime);

            int result = 1;
            int lineTimeCount = (int)(exposureTime / propAttr.dbValStep);

            if (lineTimeCount > value)
            {
                result = (int)(lineTimeCount / value);
            }
            else
            {
                result = 1;
                lineTimeCount = value;
                exposureTime = lineTimeCount * propAttr.dbValStep;

                // Change the exposure time
                TUCamera.TUCAM_Prop_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDPROP.TUIDP_EXPOSURETM, exposureTime);

                //      exposureTime = exposureTime * 1000;
            }

            return result;
        }

        double CalculateLineIntervalTime(int delay)
        {
            TUCAM_PROP_ATTR propAttr;
            propAttr.nIdxChn = 0;
            propAttr.idProp = (int)TUCAM_IDPROP.TUIDP_EXPOSURETM;
            propAttr.dbValStep = 0;
            propAttr.dbValDft = 0;
            propAttr.dbValMin = 0;
            propAttr.dbValMax = 0;
            TUCamera.TUCAM_Prop_GetAttr(m_opCam.hIdxTUCam, ref propAttr);

            return (1 + 1.0 * delay) * propAttr.dbValStep * 1000.0;
        }

        void UpdateSlitHeightRange()
        {
            int imgMode = 0;
            TUCamera.TUCAM_Capa_GetAttr(m_opCam.hIdxTUCam, ref m_slitHeightAttr);
            TUCamera.TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANSLIT, ref m_slitHeight);
            TUCamera.TUCAM_Capa_GetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_IMGMODESELECT, ref imgMode);

            // HighSpeed Mode
            if ((0x03 == imgMode || 0x04 == imgMode) && (int)ROLLING_SCAN_MODE.OFF != m_rollingScanMode)
            {
                m_slitHeightAttr.nValMin = 2;
                m_slitHeightAttr.nValStep = 2;

                m_slitHeight = ((m_slitHeight + 1) >> 1) << 1;
                m_slitHeight = Math.Min(Math.Max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);
            }
            else
            {
                m_slitHeightAttr.nValMin = 1;
                m_slitHeightAttr.nValStep = 1;
            }

            if ((int)ROLLING_SCAN_MODE.SLIT_HEIGHT == m_rollingScanMode)
            {
                m_slitHeight = Math.Min(Math.Max(m_slitHeight, m_slitHeightAttr.nValMin), m_slitHeightAttr.nValMax);
                TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANSLIT, m_slitHeight);

                m_lineTimeDelay = ConvertLineTimeDelayToSlitHeight(m_slitHeight / m_slitHeightAttr.nValStep);
                m_lineTimeDelay = Math.Min(Math.Max(m_lineTimeDelay, m_lineTimeAttr.nValMin), m_lineTimeAttr.nValMax);

                TUCamera.TUCAM_Capa_SetValue(m_opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_ROLLINGSCANLTD, m_lineTimeDelay);
                m_lineIntervalTime = CalculateLineIntervalTime(m_lineTimeDelay);
            }
        }
    }
    
}
