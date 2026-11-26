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
using System.IO;

namespace SingleCamera
{
    public partial class PanelControl : UserControl
    {
        private HelperCamera m_helperCamera;      // camera helper object
        private HelperImageSave m_helperSave;     // image save helper object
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

        public void SetHelperCameraPointer(HelperCamera helper) 
        {
            if (null != helper)
            {
                var opCam = helper.GetHandleParameter();
                m_helperSave = new HelperImageSave(opCam, this.Handle);
                helper.SetHelperSavePointer(m_helperSave);

            }
            m_helperCamera = helper; 
        }

        #region UI
        public void EnablePanel()
        {
            var enabled = (null != m_helperSave) ? true : false;

            if (null != m_helperSave)
                enabled = enabled & !m_helperSave.isSaving();

            this.buttonSave.Enabled = enabled;
            this.textBoxPath.Enabled = enabled;
            this.buttonChoosePath.Enabled = enabled;
            this.labelPath.Enabled = enabled;

            this.labelFrames.Enabled = enabled;
            this.numericUpDownFrames.Enabled = enabled;
            this.labelPath.Enabled = enabled;
            this.textBoxPath.Enabled = enabled;
            this.labelName.Enabled = enabled;
            this.textBoxName.Enabled = enabled;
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
            UpdateExposureTime((ulong) exposure * 1000);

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

            //save
            string name = "";
            m_helperCamera.GetInfo((int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref name);
            this.textBoxPath.Text = System.Environment.CurrentDirectory + "\\" + name;

        }
        #endregion

        #region camera control 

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
        #endregion

        #region image save
        private void buttonChoosePath_Click(object sender, EventArgs e)
        {
            FolderBrowserDialog folderBrowser = new FolderBrowserDialog();
            folderBrowser.ShowDialog();
            this.textBoxPath.Text = folderBrowser.SelectedPath;
        }

        private void buttonSave_Click(object sender, EventArgs e)
        {
            if (m_helperSave == null || m_helperSave.isSaving())
            {
                return;
            }

            setImageName();
            setPath();

            var path = m_helperSave.getPath();

            //wheter the folder exists, create if it does not exist.
            if (!Directory.Exists(path))
            {
                Directory.CreateDirectory(path);
            }

            m_helperSave.startSaving();
            EnablePanel();
        }


        private void textBoxName_TextChanged(object sender, EventArgs e)
        {
            if (null == m_helperSave)
            {
                return;
            }

            m_helperSave.setName(this.textBoxName.Text);
        }

        private void textBoxPath_TextChanged(object sender, EventArgs e)
        {
            if (null == m_helperSave)
            {
                return;
            }

            m_helperSave.setPath(this.textBoxPath.Text);
        }

        private void numericUpDownFrames_ValueChanged(object sender, EventArgs e)
        {
            if (null == m_helperSave)
            {
                return;
            }

            m_helperSave.setFrames((int)this.numericUpDownFrames.Value);
        }

        private void setImageName()
        {
            if (null == m_helperSave)
            {
                return;
            }

            this.textBoxName.Text = m_helperSave.getName();
        }

        private void setPath()
        {
            if (null == m_helperSave)
            {
                return;
            }
            this.textBoxPath.Text = m_helperSave.getPath();
        }

        protected override void WndProc(ref Message m)
        {
            switch(m.Msg)
            {
                case HelperCamera.SAVE_STOP:
                    {
                        EnablePanel();
                    }
                break;
                default:
                    {
                        base.WndProc(ref m);
                        break;
                    }

            }
        }

        #endregion


        protected override void OnControlRemoved(ControlEventArgs e)
        {
            base.OnControlRemoved(e);
            if (null != m_updateAETimer)
            {
                m_updateAETimer.Stop();
                m_updateAETimer = null;
            }
            
        }
    }
}
