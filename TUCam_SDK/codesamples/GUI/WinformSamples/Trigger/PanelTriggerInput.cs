using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using Trigger.Module;
using TUCAMERA;

namespace Trigger
{
    public partial class PannelTrigger : UserControl
    {
        int m_filter;
        int m_frames;
        int m_delayUs;
        int m_delayMs;
        int m_delaySec;

        HelperCamera m_helperCamera;
        HelperTrigger m_helperTrigger;
        public PannelTrigger()
        {
            InitializeComponent();
        }

        public void setCameraHelper(HelperCamera helperCamera)
        {
            m_helperCamera = helperCamera;
        }

        public void setTriggerHelper(HelperTrigger helperTrigger)
        {
            m_helperTrigger = helperTrigger;
        }

        protected override void OnLoad(EventArgs e)
        {
            base.OnLoad(e);
        }

        #region UI event

        private void comboBoxTriggerMode_SelectedIndexChanged(object sender, EventArgs e)
        {
            m_helperTrigger.SetTriggerMode(this.comboBoxTriggerMode.SelectedIndex);

            UpdateValue();
            ApplyTrigger();
        }

        private void comboBoxExpMode_SelectedIndexChanged(object sender, EventArgs e)
        {
            m_helperTrigger.SetExposureMode(this.comboBoxExpMode.SelectedIndex);

            UpdateValue();
            ApplyTrigger();
        }

        private void comboBoxEdgeMode_SelectedIndexChanged(object sender, EventArgs e)
        {
            m_helperTrigger.SetEdgeMode(this.comboBoxEdgeMode.SelectedIndex);

            UpdateValue();
            ApplyTrigger();
        }

        private void numericUpDownFrames_ValueChanged(object sender, EventArgs e)
        {
            SetFramesPerSignal();
        }

        private void numericUpDownFilter_ValueChanged(object sender, EventArgs e)
        {
            SetSignalFilter();
        }

        private void numericUpDown3_ValueChanged(object sender, EventArgs e)
        {
            int value = (int)this.numericUpDownSec.Value;
            if (value > 59)
            {
                value = 59;
            }
        }

        private void numericUpDown4_ValueChanged(object sender, EventArgs e)
        {
            int value = (int)this.numericUpDownMs.Value;
            if (value > 999)
            {
                value = 999;
            }
        }

        private void numericUpDown5_ValueChanged(object sender, EventArgs e)
        {
            int value = (int)this.numericUpDownUs.Value;
            if (value > 999)
            {
                value = 999;
            }
        }

        private void buttonSnap_Click(object sender, EventArgs e)
        {
            if (null != m_helperTrigger)
            {
                m_helperTrigger.DoSoftwareTrigger();
            }
        }

        private void buttonStop_Click(object sender, EventArgs e)
        {
            ApplyTrigger();
        }

        private void buttonDelayOK_Click(object sender, EventArgs e)
        {
            SetDelayTime();
            ApplyTrigger();
        }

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
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_START, 0, 0);
            }

            UpdateLiveButtonText();
        }

        private void ApplyTrigger()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            if (m_helperCamera.IsCapturing())
            {
                this.buttonLive.PerformClick() ;
            }

            this.buttonLive.PerformClick();
        }
        #endregion

        #region ui update

        private void SuspendLayout()
        {
            this.comboBoxEdgeMode.SelectedIndexChanged -= comboBoxEdgeMode_SelectedIndexChanged;
            this.comboBoxExpMode.SelectedIndexChanged -= comboBoxExpMode_SelectedIndexChanged;
            this.comboBoxTriggerMode.SelectedIndexChanged -= comboBoxTriggerMode_SelectedIndexChanged;
        }

        private void ResumeLayout()
        {
            this.comboBoxEdgeMode.SelectedIndexChanged += comboBoxEdgeMode_SelectedIndexChanged;
            this.comboBoxExpMode.SelectedIndexChanged += comboBoxExpMode_SelectedIndexChanged;
            this.comboBoxTriggerMode.SelectedIndexChanged += comboBoxTriggerMode_SelectedIndexChanged;
        }
        public void EnablePanel()
        {
            var enabled = (null == m_helperCamera || !m_helperCamera.IsOpened()) ? false : true;
            this.groupBox1.Enabled = enabled;
           
        }

        public void UpdateValue()
        {
            if (null == m_helperCamera || null == m_helperTrigger)
            {
                return;
            }

            UpdateLiveButtonText();

            var trigIn = m_helperTrigger.GetTriggerInput();
            this.buttonSnap.Enabled = (int)TUCAM_CAPTURE_MODES.TUCCM_TRIGGER_SOFTWARE == trigIn.nTgrMode ? true : false;

            SuspendLayout();
            this.comboBoxTriggerMode.SelectedIndex = m_helperTrigger.GetTriggerModeIndex();
            this.comboBoxEdgeMode.SelectedIndex = trigIn.nEdgeMode;
            this.comboBoxExpMode.SelectedIndex = trigIn.nExpMode;
            ResumeLayout();

            UpdateDelayTime(trigIn.nDelayTm);

            m_frames = trigIn.nFrames;
            m_filter = m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_SIGNALFILTER);

            EnabledEdgeMode();
            EnabledDelayTime();
            EnabledExposureMode();
            EnabledSignalFilter();
            EnabledFramesPerSignal();
        }

        public void UpdateParameterRange()
        {
            UpdateEdgeModeRange();
            UpdateTriggerModeRange();
            UpdateExposureModeRange();

            EnabledEdgeMode();
            EnabledDelayTime();
            EnabledExposureMode();
            EnabledSignalFilter();
            EnabledFramesPerSignal();
        }

        void EnabledEdgeMode()
        {
            bool enabled = (null == m_helperTrigger ? false : true);
            enabled = enabled && (m_helperTrigger.EnabledEdgeMode() ? true : false);

            this.comboBoxEdgeMode.Enabled = enabled;
            this.labelEdgeMode.Enabled = enabled;
        }

        void EnabledDelayTime()
        {
            bool enabled = (null == m_helperTrigger ? false : true);
            enabled = enabled && (m_helperTrigger.EnabledDelayTime() ? true : false);

            this.labelDelay.Enabled = enabled;
            this.buttonDelayOK.Enabled = enabled;

            this.labelDSec.Enabled = enabled;
            this.numericUpDownSec.Enabled = enabled;

            this.labelDMs.Enabled = enabled;
            this.numericUpDownMs.Enabled = enabled;

            this.labelDUs.Enabled = enabled;
            this.numericUpDownUs.Enabled = enabled;
        }

        void EnabledExposureMode()
        {
            bool enabled = (null == m_helperTrigger ? false : true);
            enabled = enabled && (m_helperTrigger.EnabledExposureMode() ? true : false);

            this.comboBoxExpMode.Enabled = enabled;
            this.labelExpMode.Enabled = enabled;
        }

        void EnabledSignalFilter()
        {
            bool enabled = (null == m_helperTrigger ? false : true);
            enabled = enabled && (m_helperTrigger.EnabledSignalFilter() ? true : false);

            this.labelFilter.Enabled = enabled;
            this.numericUpDownFilter.Enabled = enabled;
        }

        void EnabledFramesPerSignal()
        {
            bool enabled = (null == m_helperTrigger ? false : true);
            enabled = enabled && (m_helperTrigger.EnabledFramesPerSignal() ? true : false);

            this.labelFrames.Enabled = enabled;
            this.numericUpDownFrames.Enabled = enabled;
        }

        void UpdateEdgeModeRange()
        {
            this.comboBoxEdgeMode.ResetText();
            this.comboBoxEdgeMode.Items.Add("Falling");
            this.comboBoxEdgeMode.Items.Add("Rising");
            SuspendLayout();
            this.comboBoxEdgeMode.SelectedIndex = 1;
            ResumeLayout();
        }

        void UpdateTriggerModeRange()
        {
            if (null == m_helperTrigger)
            {
                return;
            }

            List<string> modes = new List<string>();
            m_helperTrigger.GetTriggerModeList(ref modes);

            var count = (int)modes.Count();
            this.comboBoxTriggerMode.Items.Clear();

            for (int i = 0; i < count; ++i)
            {
                this.comboBoxTriggerMode.Items.Add(modes.ElementAt(i) + "");
            }

            SuspendLayout();
            this.comboBoxTriggerMode.SelectedIndex = 0;
            ResumeLayout();
        }

        void UpdateExposureModeRange()
        {
            this.comboBoxExpMode.Items.Clear();
            this.comboBoxExpMode.ResetText();
            this.comboBoxExpMode.Items.Add("Timed");
            this.comboBoxExpMode.Items.Add("Width");
            
            SuspendLayout();
            this.comboBoxExpMode.SelectedIndex = 0;
            ResumeLayout();
        }

        void UpdateDelayTime(long time)
        {
            m_delaySec = (int)(time / (1000 * 1000)) % 60;
            m_delayMs = (int)(time / 1000) % 1000;
            m_delayUs = (int)time % 1000;

            numericUpDownSec.Value = m_delaySec;
            numericUpDownMs.Value = m_delayMs;
            numericUpDownUs.Value = m_delayUs;
        }

        void UpdateLiveButtonText()
        {
            if (null == m_helperCamera)
                return;

            this.buttonLive.Text = m_helperCamera.IsCapturing() ? "Stop" : "Live";
        }

        void SetDelayTime()
        {
            int delayTime = m_delaySec * 1000 * 1000 + m_delayMs * 1000 + m_delayUs;

            if (delayTime > 10000000)
            {
                delayTime = 10000000;
                m_delaySec = 10;
                m_delayMs = 0;
                m_delayUs = 0;
            }

            if (null == m_helperTrigger)
            {
                return;
            }

            m_helperTrigger.SetDelayTime(delayTime);
        }

        void SetSignalFilter()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            int step = 0;
            int minValue = 0;
            int maxValue = 0;
            if (!m_helperCamera.GetCapaRange((int)TUCAM_IDCAPA.TUIDC_SIGNALFILTER, ref minValue, ref maxValue, ref step))
            {
                return;
            }

            m_filter = Math.Min(Math.Max(m_filter, minValue), maxValue);
            m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_SIGNALFILTER, m_filter);

            this.numericUpDownFilter.Value = m_filter;
        }

        void SetFramesPerSignal()
        {
            if (null == m_helperTrigger)
            {
                return;
            }

            if (m_frames > 0xFFFF)
            {
                m_frames = 0xFFFF;
            }

            m_frames = Math.Max(m_frames, 1);;
            this.numericUpDownFrames.Value = m_frames;

            m_helperTrigger.SetFramesPerSignal(m_frames);
        }

        #endregion

    }
}
