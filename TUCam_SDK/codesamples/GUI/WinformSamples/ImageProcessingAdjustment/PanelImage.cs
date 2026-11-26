using ImageProcessingAdjustment.Module;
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

namespace ImageProcessingAdjustment
{
    public partial class PanelImage : UserControl
    {
        HelperCamera m_helperCamera;

        double m_percentageStep;
        double m_percentageValue;
        Timer updateLevelLTimer;

        public void SetHelperCameraPointer(HelperCamera helperCamera)
        {
            m_helperCamera = helperCamera;
        }

        public PanelImage()
        {
            InitializeComponent();
        }

        #region Update UI
        public void EnablePanel()
        {
            var enabled = (null == m_helperCamera || !m_helperCamera.IsOpened()) ? false : true;
            this.groupBox1.Enabled = enabled;
        }
        public void UpdateValue()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            UpdateLiveButtonText();
            UpdateIgnorePercentage();
            
            // Get current left level value
            double levelLeft = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_LFTLEVELS);
            this.trackBarLevelL.Value = (int)levelLeft;

            // Get current right level value
            double levelRight = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_RGTLEVELS);
            this.trackBarLevelR.Value = (int)levelRight;

            // Get current gamma value
            double gamma = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_GAMMA);
            this.trackBarGamma.Value = (int)gamma;

            // Get current contrast value
            double contrast = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CONTRAST);
            this.trackBarConstrast.Value = (int)contrast;

            // Get current sharpen value
            double sharpen = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_SHARPNESS);
            this.trackBarSharpen.Value = (int)sharpen;

            // Get current offset value
            double offset = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_BLACKLEVEL);
            this.trackBarOffset.Value = (int)offset;

            // Get current permeability value
            double permeability = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_ENHANCE_STRENGTH);
            this.trackBarPermeability.Value = (int)permeability;

            // Get current dpc value
            double dpc = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_DPCLEVEL);
            this.trackBarDPC.Value = (int)dpc;

            // Get current auto levels status
            int atLevels = m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATLEVELS);
            this.checkBoxLevelLeft.Checked = atLevels == 0x01;
            this.checkBoxLevelRight.Checked = atLevels == 0x02;

            UpdateAutoLevelsLeft();
            UpdateAutoLevelsRight();
        }

        public void UpdateParameterRange()
        {
            UpdateLevelLeftRange();
            UpdateLevelRightRange();
            UpdateGammaRange();
            UpdateContrastRange();
            UpdateShaprenRange();
            UpdateOffsetRange();
            UpdatePermeabilityRange();
            UpdateDPCRange();
            UpdateIgnorePercentageStep();
        }

        void UpdateLiveButtonText()
        {
            if (null == m_helperCamera)
                return;

            this.buttonLive.Text = m_helperCamera.IsCapturing() ? "Stop" : "Live";
        }
        void UpdateLevelLeftRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update left level value range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_LFTLEVELS, ref minValue, ref maxValue, ref step))
            {
                this.trackBarLevelL.SetRange((int)minValue, (int)maxValue);
                return;
            }
            this.labelLeft.Enabled = false;
            this.trackBarLevelL.Enabled = false;
            this.textBoxLeft.Enabled = false;
        }

        void UpdateLevelRightRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update right level value range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_RGTLEVELS, ref minValue, ref maxValue, ref step))
            {
                this.trackBarLevelR.SetRange((int)minValue, (int)maxValue);
                return;
            }
            this.labelRight.Enabled = false;
            this.trackBarLevelR.Enabled = false;
            this.textBoxRight.Enabled = false;
        }

        void UpdateGammaRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update left level value range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_GAMMA, ref minValue, ref maxValue, ref step))
            {
                this.trackBarGamma.SetRange((int)minValue, (int)maxValue);
                return;
            }
            this.labelGamma.Enabled = false;
            this.trackBarGamma.Enabled = false;
            this.textBoxGamma.Enabled = false;
        }

        void UpdateContrastRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update left level value range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_CONTRAST, ref minValue, ref maxValue, ref step))
            {
                this.trackBarConstrast.SetRange((int)minValue, (int)maxValue);
                return;
            }
            this.labelContrast.Enabled = false;
            this.trackBarConstrast.Enabled = false;
            this.textBoxConstrast.Enabled = false;
        }

        void UpdateShaprenRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update left level value range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_SHARPNESS, ref minValue, ref maxValue, ref step))
            {
                this.trackBarSharpen.SetRange((int)minValue, (int)maxValue);
                return;
            }
            this.labelSharpen.Enabled = false;
            this.trackBarSharpen.Enabled = false;
            this.textBoxSharpen.Enabled = false;
        }

        void UpdateOffsetRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update left level value range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_BLACKLEVEL, ref minValue, ref maxValue, ref step))
            {
                this.trackBarOffset.SetRange((int)minValue, (int)maxValue);
                return;
            }
            this.labelOffset.Enabled = false;
            this.trackBarOffset.Enabled = false;
            this.textBoxOffset.Enabled = false;
        }

        void UpdatePermeabilityRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update permeability value range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_ENHANCE_STRENGTH, ref minValue, ref maxValue, ref step))
            {
                this.trackBarPermeability.SetRange((int)minValue, (int)maxValue);
                return;
            }
            this.labelPer.Enabled = false;
            this.trackBarPermeability.Enabled = false;
            this.textBoxPermeability.Enabled = false;
        }

        void UpdateDPCRange()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update DPC value range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_DPCLEVEL, ref minValue, ref maxValue, ref step))
            {
                this.trackBarDPC.SetRange((int)minValue, (int)maxValue);
                return;
            }
            this.labelDPC.Enabled = false;
            this.trackBarDPC.Enabled = false;
            this.textBoxDPC.Enabled = false;
        }

        void UpdateIgnorePercentage()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update ignore percent value range
            double percentage = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_ATLEVEL_PERCENTAGE);

            if (percentage < 1)
            {
                percentage = 0;
            }
            else
            {
                percentage /= 100;
            }
            this.numericUpDownIgnore.Value = new Decimal(percentage);
        }

        void UpdateIgnorePercentageStep()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update ignore percentage value range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_ATLEVEL_PERCENTAGE, ref minValue, ref maxValue, ref step))
            {
                m_percentageStep = step;
                this.numericUpDownIgnore.Increment = new Decimal(0.01f);
                return;
            }

            // Not support
            this.labelPercent.Enabled = false;
            this.numericUpDownIgnore.Enabled = false;
            this.labelIgnore.Enabled = false;
        }

        void SetIgnorePercentage(double value)
        {
            if(null == m_helperCamera)
            {
                return;
            }

            m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_ATLEVEL_PERCENTAGE, (value * 100 + 0.0005));
            UpdateIgnorePercentage();
        }


        void UpdateAutoLevelsLeft()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            var atLevles = m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATLEVELS);
            var enabledLeft = (atLevles == 0x01 || atLevles == 0x03) ? false : true;

            this.labelLeft.Enabled = enabledLeft;
            this.trackBarLevelL.Enabled = enabledLeft;
            this.textBoxLeft.Enabled = enabledLeft;

            if (this.checkBoxLevelLeft.Checked)
            {
                startTimer();
            }
            else
            {
                double propValue = 0.0; ;
                m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_LFTLEVELS, ref propValue);
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_LFTLEVELS, propValue);
                this.trackBarLevelL.Value = (int)propValue;
            }
        }

        void UpdateAutoLevelsRight()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            var atLevles = m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATLEVELS);
            var enabledRight = (atLevles == 0x02 || atLevles == 0x03) ? false : true;

            this.labelRight.Enabled = enabledRight;
            this.trackBarLevelR.Enabled = enabledRight;
            this.textBoxRight.Enabled = enabledRight;

            if (this.checkBoxLevelRight.Checked)
            {
                startTimer();
            }
            else
            {
                double propValue = 0.0; ;
                m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_LFTLEVELS, ref propValue);
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_LFTLEVELS, propValue);
                this.trackBarLevelL.Value = (int)propValue;
            }
        }

        private void UpdateLevelLTimer_Tick(object sender, EventArgs e)
        {
            if (this.checkBoxLevelLeft.Checked)
            {
                // Get current left level value
                var value = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_LFTLEVELS);
                this.trackBarLevelL.Value =(int)value;
                this.textBoxLeft.Text = value + "";
            }
            
            if(this.checkBoxLevelRight.Checked)
            {
                // Get current right level value
                var value = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_RGTLEVELS);
                this.trackBarLevelR.Value = (int)value;
                this.textBoxRight.Text = value + "";

            }
        }

        void startTimer()
        {
            if (updateLevelLTimer == null)
            {
                updateLevelLTimer = new Timer();
                updateLevelLTimer.Interval = 1000;
                updateLevelLTimer.Tick += UpdateLevelLTimer_Tick;
                updateLevelLTimer.Start();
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
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_STOP, 0, 0);
            }
            else
            {
                m_helperCamera.StartCapturing();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_START, 0, 0);
            }

            UpdateLiveButtonText();
        }

        private void buttonDefault_Click(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            double propValue = 0.0;
            
            // Set default 
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_ATLEVEL_PERCENTAGE, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_ATLEVEL_PERCENTAGE, propValue);
            }

            // Set default left level value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_LFTLEVELS, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_LFTLEVELS, propValue);
            }

            // Set default right level value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_RGTLEVELS, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_RGTLEVELS, propValue);
            }

            // Set default gamma value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_GAMMA, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_GAMMA, propValue);
            }

            // Set default contrast value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_CONTRAST, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_CONTRAST, propValue);
            }

            // Set default sharpen value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_SHARPNESS, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_SHARPNESS, propValue);
            }

            // Set default offset value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_BLACKLEVEL, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_BLACKLEVEL, propValue);
            }

            // Set default permeability value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_ENHANCE_STRENGTH, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_ENHANCE_STRENGTH, propValue);
            }

            // Set default dpc value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_DPCLEVEL, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_DPCLEVEL, propValue);
            }

            int capaValue = 0;

            // Set default dpc value
            if (m_helperCamera.GetCapaDefaultValue((int)TUCAM_IDCAPA.TUIDC_ATLEVELS, ref capaValue))
            {
                m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATLEVELS, capaValue);
            }

            UpdateValue();
        }

        private void numericUpDownIgnore_ValueChanged(object sender, EventArgs e)
        {
            int value = (int)(((float)this.numericUpDownIgnore.Value) * 100 + 0.005);

            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_ATLEVEL_PERCENTAGE, value);
            }

            UpdateIgnorePercentage();

        }

        private void trackBarLevelL_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarLevelL.Value;

            this.textBoxLeft.Text = nPos + "";
            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_LFTLEVELS, (double)nPos);
            }
        }

        private void trackBarLevelR_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarLevelR.Value;

            this.textBoxRight.Text = nPos + "";
            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_RGTLEVELS, (double)nPos);
            }
        }

        private void trackBarGamma_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarGamma.Value;

            this.textBoxGamma.Text = nPos + "";
            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_GAMMA, (double)nPos);
            }

        }

        private void trackBarConstrast_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarConstrast.Value;

            this.textBoxConstrast.Text = nPos + "";
            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_CONTRAST, (double)nPos);
            }
        }

        private void trackBarSharpen_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarSharpen.Value;

            this.textBoxSharpen.Text = nPos + "";
            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_SHARPNESS, (double)nPos);
            }
        }

        private void trackBarOffset_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarOffset.Value;

            this.textBoxOffset.Text = nPos + "";
            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_BLACKLEVEL, (double)nPos);
            }
        }

        private void trackBarPermeability_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarPermeability.Value;

            this.textBoxPermeability.Text = nPos + "";
            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_ENHANCE_STRENGTH, (double)nPos);
            }

        }

        private void trackBarDPC_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarDPC.Value;

            this.textBoxDPC.Text = nPos + "";
            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_DPCLEVEL, (double)nPos);
            }
        }

        private void checkBoxLevelLeft_CheckedChanged(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            int atLeft = this.checkBoxLevelLeft.Checked ? 1 : 0;
            int atRight = this.checkBoxLevelRight.Checked ? 1 : 0;
            int atLevels = (atRight << 1) | atLeft;

            if (0 != atLevels)
            {
                // If auto levles turn on, the histogram statistics must be enabled
                // Enabled real-time histogram statistics may reduce frame rates
                m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_HISTC, 1);
            }
            else
            {
                m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_HISTC, 0);
            }

            m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATLEVELS, atLevels);
            UpdateAutoLevelsLeft();
        }

        private void checkBoxLevelRight_CheckedChanged(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            int atLeft = this.checkBoxLevelLeft.Checked ? 1 : 0;
            int atRight = this.checkBoxLevelRight.Checked ? 1 : 0;
            int atLevels = (atRight << 1) | atLeft;

            if (0 != atLevels)
            {
                // If auto levles turn on, the histogram statistics must be enabled
                // Enabled real-time histogram statistics may reduce frame rates
                m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_HISTC, 1);
            }
            else
            {
                m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_HISTC, 0);
            }

            m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATLEVELS, atLevels);
            UpdateAutoLevelsRight();
        }
    }
    #endregion


}
