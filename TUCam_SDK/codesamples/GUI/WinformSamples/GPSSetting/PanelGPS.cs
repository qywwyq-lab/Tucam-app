using GPSSetting.Module;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using TUCAMERA;

namespace GPSSetting
{
    public partial class PanelGPS : UserControl
    {
        HelperCamera m_helperCamera;
        PanelDraw m_panelDraw;
        int m_sec;
        int m_min;
        int m_hour;

        bool m_gpsStart;
        bool m_canIntervalChange;

        UInt64 m_frames;
        UInt64 m_interval;
        UInt64 m_intervalMin;
        Timer m_updateGPSTimer;


        public PanelGPS()
        {
            InitializeComponent();
            m_hour = 0;
            m_min = 0;
            m_sec = 0;
            m_frames = 0;
            m_interval = 0;
            m_intervalMin = 0;
            m_gpsStart = false;
            m_canIntervalChange = true;
        }

        public void SetHelperCameraPointer(HelperCamera helperCamera)
        {
            m_helperCamera = helperCamera;
        }
        #region update UI

        public void EnablePanel()
        {
            bool enabled = (null == m_helperCamera || !m_helperCamera.IsOpened()) ? false : true;

            this.buttonGPSStart.Enabled = enabled;
            this.buttonGPSStart.Enabled = enabled;

            EnableGPSPanel(false);
        }

        public void EnableGPSPanel(bool enabled)
        {
            this.groupBox.Enabled = enabled;
        }

        public void UpdateParameterRange()
        {

        }

        public void UpdateValue()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            UpdateLiveButtonText();
        }

        void UpdateLiveButtonText()
        {
            if (null == m_helperCamera)
                return;

            this.buttonLive.Text = m_helperCamera.IsCapturing() ? "Stop" : "Live";
        }

        void UpdateGPSStartButtonText()
        {
            if (null == m_helperCamera)
                return;

            this.buttonGPSStart.Text = m_gpsStart ? "GPS Stop" : "GPS Start";
        }

        void UpdateStartTime()
        {
            updateData();
            ulong time = (ulong)((m_hour << 16) + (m_min << 8) + m_sec); 

            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_START_TIME, time);
            }
        }

        void UpdateFrameNumber()
        {
            updateData();

            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_FRAME_NUMBER, (double)m_frames);
            }
        }

        void UpdateIntervalTime()
        {
            updateData();

            if (null == m_helperCamera)
            {
                return;
            }

            if (m_interval < m_intervalMin)
            {
                m_interval = m_intervalMin;
            }

            m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_INTERVAL_TIME, (double)m_interval);

        }

        void RefreshIntervalTime()
        {
            if (!m_gpsStart)
            {
                return;
            }

            if (null == m_helperCamera)
            {
                return;
            }

            double rate = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_FRAME_RATE);
            if (rate < 0.001)
            {
                return;
            }

            double time = 1000000 / rate;
            m_intervalMin = (uint)Math.Ceiling(time * 1.002) + 60;

            if (m_interval < m_intervalMin)
            {
                m_canIntervalChange = false;
                m_interval = m_intervalMin;

                string text;
                text = string.Format("{0:ull}", m_interval);

                this.textBoxInterval.Text = text;
                m_canIntervalChange = true;
            }
        }

        string GetUTCTime()
        {
            string utcTime = "";
            if (null == m_helperCamera)
            {
                return utcTime;
            }

            m_helperCamera.GetInfo((int)TUCAM_IDINFO.TUIDI_UTCTIME, ref utcTime);

            utcTime.Insert(2, "-");
            utcTime.Insert(5, "-");
            utcTime.Insert(8, "-");
            utcTime.Insert(11, ":");
            utcTime.Insert(14, ":");

            return utcTime;
        }

        void GetLongitudeLatitude(ref string longitude, ref string latitude)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            string value = "";
            // Get camera longitude and latitude string value
            m_helperCamera.GetInfo((int)TUCAM_IDINFO.TUIDI_LONGITUDE_LATITUDE, ref value);

            if (string.Empty == value)
            {
                return;
            }

            string latitudeUnit;
            string longitudeUnit;

            string[] subStrings = value.Split(',');
            latitude = subStrings[0];
            longitude = subStrings[2];
            latitudeUnit = subStrings[1];

            longitudeUnit = value.Substring(value.Length - 1);

            double valLongitude = double.Parse(longitude);
            double valLatitude = double.Parse(latitude);

            //Parse the latitude value
            latitude = string.Format("{0:3f}", valLatitude);
            latitude += latitudeUnit;

            longitude = string.Format("{0:3f}", valLongitude);
            longitude += longitudeUnit;
        }

        #endregion

        private void buttonLive_Click(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            if (m_helperCamera.IsCapturing())
            {
                m_helperCamera.StopCapturing();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_STOP, 0, 0);
            }
            else
            {
                m_helperCamera.StartCapturing();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_STOP, 0, 0);
            }

            UpdateLiveButtonText();
        }

        private void buttonGPSStart_Click(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            m_gpsStart = !m_gpsStart;
            UpdateGPSStartButtonText();

            bool isLiving = m_helperCamera.IsCapturing();

            if (isLiving)
            {
                m_helperCamera.StopCapturing();
            }

            if (m_gpsStart)
            {
                // Set GPS trigger mode
                // Must support TUCCM_TRIGGER_GPS mode, otherwise, it will be set back TUCCM_SEQUENCE mode
                TUCAM_TRIGGER_ATTR trigAttr;
                trigAttr.nEdgeMode = 0;
                trigAttr.nExpMode = 0;
                trigAttr.nTgrMode = 0;
                trigAttr.nDelayTm = 0;
                trigAttr.nFrames = 0;
                trigAttr.nBufFrames = 0;
                m_helperCamera.GetTrigger(ref trigAttr);
                trigAttr.nTgrMode = (int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_GPS;
                m_helperCamera.SetTrigger(trigAttr);

                //SetTimer(ID_TIMER_UPDATE_GPS, INTERVAL_UPDATE_GPS, NULL);
                m_updateGPSTimer = new Timer();
                m_updateGPSTimer.Tick += Timer_Tick;
                m_updateGPSTimer.Start();

                EnableGPSPanel(true);
                RefreshIntervalTime();
            }
            else
            {
                // Set sequence mode
                TUCAM_TRIGGER_ATTR trigAttr;
                trigAttr.nEdgeMode = 0;
                trigAttr.nExpMode = 0;
                trigAttr.nTgrMode = 0;
                trigAttr.nDelayTm = 0;
                trigAttr.nFrames = 0;
                trigAttr.nBufFrames = 0;
                m_helperCamera.GetTrigger(ref trigAttr);
                trigAttr.nTgrMode = (int)TUCAM_CAPTURE_MODES.TUCCM_SEQUENCE;
                m_helperCamera.SetTrigger(trigAttr);

                //KillTimer(ID_TIMER_UPDATE_GPS);
                if (null != m_updateGPSTimer)
                {
                    m_updateGPSTimer.Stop();
                }
                EnableGPSPanel(false);
            }

            if (isLiving)
            {
                m_helperCamera.StartCapturing();
            }
        }

        private void Timer_Tick(object sender, EventArgs e)
        {
            string utcTime = GetUTCTime();
            this.textBoxTime.Text = utcTime;

            string longitude = "";
            string latitude = "";
            GetLongitudeLatitude(ref longitude, ref latitude);

            this.textBoxLongitude.Text = longitude;
            this.textBoxLatitude.Text = latitude;
        }

        private void buttonApply_Click(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            updateData();
            if (m_interval < m_intervalMin)
            {
                m_interval = m_intervalMin;
            }

            string text = "";
            m_canIntervalChange = false;
            text = string.Format("{0:ull}", m_interval);
            this.textBoxInterval.Text = text;
            m_canIntervalChange = true;

            UpdateFrameNumber();
            UpdateStartTime();
            UpdateIntervalTime();
            RefreshIntervalTime();

            m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_GPS_APPLY, 0x00);
        }

        private void updateData()
        {
            if (null == m_helperCamera)
            {
                return;
            }    

            m_sec = (int)this.numericUpDownSec.Value;
            m_min = (int)this.numericUpDownMin.Value;
            m_hour = (int)this.numericUpDownHour.Value;
        }
    }
}
