using SingleCamera.Module;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;

namespace SingleCamera
{
    public partial class PanelControl : UserControl
    {
        private HelperCamera m_helperCamera;
        private int m_expStep;
        int m_expMS;
        int m_expUS;
        int m_expSec;
        Timer m_updateAETimer;

        public PanelControl()
        {
            InitializeComponent();
            EnablePanel();
        }

        public void SetHelperCameraPointer(HelperCamera helper) { m_helperCamera = helper; }

        public void EnablePanel()
        {
            bool isOpened = false;
            bool isLiving = false;

            if (null != m_helperCamera)
            {
                if (m_helperCamera.IsOpened())
                {
                    isOpened = true;
                }

                if (m_helperCamera.IsCapturing())
                {
                    isLiving = true;
                }
            }

            this.buttonLive.Enabled = isOpened;

            this.labelResolution.Enabled = isOpened;
            this.comboBoxResolution.Enabled = isOpened;

            this.textBoxAE.Enabled = isOpened;
            this.comboBoxAE.Enabled = isOpened;
            this.labelAEMode.Enabled = isOpened;

            this.labelGain.Enabled = isOpened;
            this.trackBarGain.Enabled = isOpened;

            this.LabelSec.Enabled = isOpened;
            this.labelMs.Enabled = isOpened;
            this.labelUs.Enabled = isOpened;

            this.numericUpDownSec.Enabled = isOpened;
            this.numericUpDownMs.Enabled = isOpened;
            this.numericUpDownus.Enabled = isOpened;

            this.buttonOK.Enabled = isOpened;

        }

        private void EnableAutoExposure(bool isAuto)
        {
            this.numericUpDownSec.Enabled = !isAuto;
            this.numericUpDownMs.Enabled = !isAuto;
            this.numericUpDownus.Enabled = !isAuto;

            this.labelMs.Enabled = !isAuto;
            this.labelUs.Enabled = !isAuto;
            this.LabelSec.Enabled = !isAuto;

            this.labelGain.Enabled = !isAuto;
            this.trackBarGain.Enabled = !isAuto;
            this.textBoxAE.Enabled = !isAuto;

            this.buttonOK.Enabled = !isAuto;
        }

        public void UpdateParameterRange()
        {
            UpdateResolutionRange();
            UpdateGlobalGainRange();
            UpdateAEModeRange();
            UpdateExposureTimeRange();
        }

        private  void UpdateResolutionRange()
        {
            if (null == m_helperCamera)
                return;

            int step = 0;
            int minValue = 0;
            int maxValue = 0;

            //Update resolution range
            if (!m_helperCamera.GetCapaRange((int)TUCAM_IDCAPA.TUIDC_RESOLUTION, ref minValue, ref maxValue, ref step))
            {
                this.labelResolution.Enabled = false;
                this.comboBoxResolution.Enabled = false;

                return;
            }

            int count = maxValue - minValue + 1;
            this.comboBoxResolution.ResetText();

            for (int i = 0; i < count; i++)
            {
                string itemName = "";
                if (m_helperCamera.GetCapaValueText((int)TUCAM_IDCAPA.TUIDC_RESOLUTION, ref itemName, i))
                {
                    this.comboBoxResolution.Items.Add(itemName);
                }

            }

            if (count > 0)
                this.comboBoxResolution.SelectedIndex = 0;
        }

        private void UpdateGlobalGainRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }
            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            //Update global gain range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_GLOBALGAIN, ref minValue, ref maxValue, ref step))
            {
                this.trackBarGain.Minimum = (int) minValue;
                this.trackBarGain.Maximum = (int) maxValue;
                return;
            }

            this.labelGain.Enabled = false;
            this.trackBarGain.Enabled = false;
            this.textBoxAE.Enabled = false;
        }

        private void UpdateAEModeRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            int step = 0;
            int minValue = 0;
            int maxValue = 0;

            //Update auto exposure mode
            if (!m_helperCamera.GetCapaRange((int)TUCAM_IDCAPA.TUIDC_ATEXPOSURE, ref minValue, ref maxValue, ref step))
            {
                this.comboBoxAE.Enabled = false;
                return;
            }

            this.comboBoxAE.ResetText();
            this.comboBoxAE.Items.Add("Manual");

            string value = maxValue > 1 ? "AE Once" : "AE Continue";
            this.comboBoxAE.Items.Add(value);

            this.comboBoxAE.SelectedIndex = 1;
        }

        private void UpdateExposureTimeRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update exposure time range
            if (!m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_EXPOSURETM, ref minValue, ref maxValue, ref step))
            {
                return;
            }

            m_expStep = (int)(step * 1000 + 0.5f);

        }

        private void UpdateExposureTime(ulong exposure)
        {
            m_expUS = (int)(exposure % 1000);
            m_expMS = (int)(exposure / 1000) % 1000;
            m_expSec = (int)(exposure / (1000 * 1000));

            //Update edit control text
            this.numericUpDownSec.Value = m_expSec;
            this.numericUpDownMs.Value = m_expMS;
            this.numericUpDownus.Value = m_expUS;
        }

        private void UpdateLiveButtonText()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            this.buttonLive.Text = m_helperCamera.IsCapturing() ? "Stop" : "Live";
        }

        public void UpdateValue()
        {
            if (null == m_helperCamera)
                return;

            UpdateLiveButtonText();

            //Get current resolution
            int resolution = m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_RESOLUTION);
            this.comboBoxResolution.SelectedIndex = resolution;

            //Get current global gain value
            double gain = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_GLOBALGAIN);            
            this.trackBarGain.Value = (int)gain;
            this.textBoxAE.Text = (int)gain + "";

            //Get current exposure time
            double exposure = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_EXPOSURETM);
            UpdateExposureTime((ulong)(exposure * 1000));

            //Get current auto exposure mode
            if (0 == m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATEXPOSURE))
            {
                this.comboBoxAE.SelectedIndex = 0;
                EnableAutoExposure(false);
            }
            else
            {
                this.comboBoxAE.SelectedIndex = 1;
                EnableAutoExposure(true);
                createAETimer();
            }

        }

        private void comboBoxAE_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            int step = 0;
            int minValue = 0;
            int maxValue = 0;

            int index = this.comboBoxAE.SelectedIndex;
            // Determine whether it is a continuous auto exposure or a single auto exposure
            if (0 != index && m_helperCamera.GetCapaRange((int)TUCAM_IDCAPA.TUIDC_ATEXPOSURE, ref minValue, ref maxValue, ref step))
            {
                index = (maxValue > 1) ? 2 : 1;
            }

            // Enable auto exposure berfore turning on the timer
            m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATEXPOSURE, index);
            EnableAutoExposure(0 == index ? false : true);

            if (0 != index)
            {
                createAETimer();
            }
            else
            {
                //Update global gain value
                double gain = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_GLOBALGAIN);

                //Update the exposure time value
                double exposure = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_EXPOSURETM);
                UpdateExposureTime((ulong)(exposure * 1000));                   
            }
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
                TUCAMERA.TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_STOP, 0, 0);
            }
            else
            {
                m_helperCamera.StartCapturing();
                TUCAMERA.TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_START, 0, 0);

                // Different resolutions have different display areas, 
                //  and it is necessary to refresh the drawing area to avoid residual local images
                TUCAMERA.TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.UPDATE_PANEL_DRAW, 0, 0);
            }

            comboBoxAE_SelectedIndexChanged(null, null);
            UpdateLiveButtonText();
        }

        private void trackBarGain_Scroll(object sender, EventArgs e)
        {
            this.textBoxAE.Text = this.trackBarGain.Value + "";
            if (null != m_helperCamera && 0 == m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATEXPOSURE))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_GLOBALGAIN, (double)this.trackBarGain.Value);
            }
        }

        private void createAETimer()
        {
            m_updateAETimer = new Timer();
            m_updateAETimer.Interval = 1000;
            m_updateAETimer.Tick += M_updateAETimer_Tick;
            m_updateAETimer.Start();
        }

        private void M_updateAETimer_Tick(object sender, EventArgs e)
        {

            if (null == m_helperCamera)
            {
                return;
            }

            //Get current auto exposure mode
            if (0 == m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATEXPOSURE))
            {
                //Turn off the automatic exposure timer
                if (m_updateAETimer != null)
                {
                    m_updateAETimer.Stop();
                    m_updateAETimer.Tick -= M_updateAETimer_Tick;
                    m_updateAETimer = null;
                }
            }

            //Update global gain value
            double gain = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_GLOBALGAIN);
            this.trackBarGain.Value = (int)gain;


            //Update exposure time value
            double exposure = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_EXPOSURETM);
            UpdateExposureTime((ulong)(exposure * 1000));
            
        }

        private void comboBoxResolution_SelectedIndexChanged(object sender, EventArgs e)
        {
            bool isLiving = m_helperCamera.IsCapturing();

            if (isLiving)
            {
                //If in living state, stop living first
                this.buttonLive.PerformClick();
            }

            //Set the camera resolution
            int index = this.comboBoxResolution.SelectedIndex;
            m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_RESOLUTION, index);

            if (isLiving)
            {
                //start capture
                this.buttonLive.PerformClick();
            }
        }

        private void buttonOK_Click(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            if (m_expSec > 3600)
            {
                m_expSec = 3600;
            }

            //Calculate exposure time in microseconds
            ulong time = (ulong)(m_expSec * 1000 * 100 + m_expMS * 1000 + m_expUS);

            //Convert to millsecond units
            double exposure = time / 1000.0f;

            m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_EXPOSURETM, exposure);

            UpdateExposureTime((ulong)(exposure * 1000));
        }

        private void numericUpDownSec_ValueChanged(object sender, EventArgs e)
        {
            m_expSec = (int)this.numericUpDownSec.Value;
        }

        private void numericUpDownMs_ValueChanged(object sender, EventArgs e)
        {
            m_expMS = (int)this.numericUpDownMs.Value;
        }

        private void numericUpDownus_ValueChanged(object sender, EventArgs e)
        {
            m_expUS = (int)this.numericUpDownus.Value;
        }
    }
}
