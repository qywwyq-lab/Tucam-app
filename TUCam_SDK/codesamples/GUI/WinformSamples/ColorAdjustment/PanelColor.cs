using ColorAdjustment.Module;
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

namespace ColorAdjustment
{
    public partial class PanelColor : UserControl
    {
        HelperCamera m_helperCamera;
        bool m_isColor;

        public PanelColor()
        {
            InitializeComponent();
            m_isColor = false;
        }

        public void SetHelperCameraPointer(HelperCamera helperCamera)
        {
            m_helperCamera = helperCamera;
        }


        #region update UI
        public void EnablePanel()
        {
            var enabled = (!m_helperCamera.IsOpened()) ? false : true;
            this.groupBox1.Enabled = enabled;
        }

        public void UpdateParameterRange()
        {
            UpdateGainRedRange();
            UpdateGainBlueRange();
            UpdateGainGreenRange();
            UpdateColorTemperatureRange();

            UpdateHueRange();
            UpdateLightRange();
            UpdateSaturationRange();
            UpdateAutoWhiteBalanceMode();
        }

        void UpdateLiveButtonText()
        {
            if (!m_helperCamera.IsOpened())
                return;

            this.buttonLive.Text = m_helperCamera.IsCapturing() ? "Stop" : "Live";
        }

        void UpdateGainRedRange()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update hue value range in the HSL color sapce
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, ref minValue, ref maxValue, ref step, 1))
            {
                //is color camera
                m_isColor = true;
                this.trackBarRed.SetRange((int)minValue, (int)maxValue);
                return;
            }

            // Not support
            this.labelRed.Enabled = false;
            this.trackBarRed.Enabled = false;
            this.textBoxRed.Enabled = false;
        }

        void UpdateGainBlueRange()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update hue value range in the HSL color sapce
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, ref minValue, ref maxValue, ref step, 3))
            {
                this.trackBarBlue.SetRange((int)minValue, (int)maxValue);
                return;
            }

            // Not support
            this.labelBlue.Enabled = false;
            this.trackBarBlue.Enabled = false;
            this.textBoxBlue.Enabled = false;
        }

        void UpdateGainGreenRange()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update hue value range in the HSL color sapce
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, ref minValue, ref maxValue, ref step, 2))
            {
                this.trackBarGreen.SetRange((int)minValue, (int)maxValue);
                return;
            }

            // Not support
            this.labelGreen.Enabled = false;
            this.trackBarGreen.Enabled = false;
            this.textBoxGreen.Enabled = false;
        }

        void UpdateAutoWhiteBalanceMode()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            int step = 0;
            int minValue = 0;
            int maxValue = 0;

            // Update auto whitebalance mode
            if (!m_helperCamera.GetCapaRange((int)TUCAM_IDCAPA.TUIDC_ATWBALANCE, ref minValue, ref maxValue, ref step))
            {
                this.labelAWB.Enabled = false;
                this.comboBoxAWB.Enabled = false;

                return;
            }

            this.comboBoxAWB.ResetText();
            this.comboBoxAWB.Items.Add("Manual");

            string text = maxValue > 1 ? "AWB Continue" : "AWB Once";
            this.comboBoxAWB.Items.Insert(1, text);

            this.comboBoxAWB.SelectedIndex = 0;
        }

        void UpdateColorTemperatureRange()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update color temperature range
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_CLRTEMPERATURE, ref minValue, ref maxValue, ref step))
            {
                trackBarColorTemp.SetRange((int)minValue, (int)maxValue);
                return;
            }

            // Not support
            this.labelColorTemp.Enabled = false;
            this.trackBarColorTemp.Enabled = false;
            this.textBoxColorTemp.Enabled = false;

        }

        void UpdateHueRange()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update hue value range in the HSL color sapce
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_HUE, ref minValue, ref maxValue, ref step))
            {
                this.trackBarHue.SetRange((int)minValue, (int)maxValue);
                return;
            }

            // Not support
            this.labelHue.Enabled = false;
            this.trackBarHue.Enabled = false;
            this.textBoxHue.Enabled = false;
        }
        void UpdateLightRange()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update hue value range in the HSL color sapce
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_LIGHT, ref minValue, ref maxValue, ref step))
            {
                this.trackBarLight.SetRange((int)minValue, (int)maxValue);
                return;
            }

            // Not support
            this.labelLight.Enabled = false;
            this.trackBarLight.Enabled = false;
            this.textBoxLight.Enabled = false;
        }
        void UpdateSaturationRange()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            double step = 0;
            double minValue = 0;
            double maxValue = 0;

            // Update hue value range in the HSL color sapce
            if (m_helperCamera.GetPropRange((int)TUCAM_IDPROP.TUIDP_SATURATION, ref minValue, ref maxValue, ref step))
            {
                this.trackBarSaturation.SetRange((int)minValue, (int)maxValue);
                return;
            }

            // Not support
            this.labelSaturation.Enabled = false;
            this.trackBarSaturation.Enabled = false;
            this.textBoxSaturation.Enabled = false;
        }

        void UpdataColorTemperature()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            int gainRed = (int)m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 1);
            int gainBlue = (int)m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 3);
            int gainGreen = (int)m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 2);

            int value = m_helperCamera.GetColorTemperatureByChannelGain(gainRed, gainGreen, gainBlue);

            // Not support
            if (value < 0)
            {
                return;
            }

            string color = "";
            m_helperCamera.GetPropValueText((int)TUCAM_IDPROP.TUIDP_CLRTEMPERATURE, ref color, value);

            this.textBoxColorTemp.Text = color;
            this.trackBarColorTemp.Value = value;
        }    

        void EnableAutoWhiteBalance(bool isAuto)
        {
            bool enabled = m_isColor && !isAuto;
            this.labelRed.Enabled = enabled;
            this.trackBarRed.Enabled = enabled;
            this.textBoxRed.Enabled = enabled;

            this.labelBlue.Enabled = enabled;
            this.trackBarBlue.Enabled = enabled;
            this.textBoxBlue.Enabled = enabled;

            this.labelGreen.Enabled = enabled;
            this.trackBarGreen.Enabled = enabled;
            this.textBoxGreen.Enabled = enabled;

            this.labelColorTemp.Enabled = enabled;
            this.trackBarColorTemp.Enabled = enabled;
            this.textBoxColorTemp.Enabled = enabled;
        }

        public void UpdateValue()
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            UpdateLiveButtonText();

            // Get current gain red value
            double gainRed = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 1);
            this.trackBarRed.Value = (int)gainRed;

            // Get current gain green value
            double gainGreen = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 2);
            this.trackBarGreen.Value = (int)gainGreen;

            // Get current gain blue value
            double gainBlue = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 3);
            this.trackBarBlue.Value = (int)gainBlue;

            // Get current hue value
            double hue = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_HUE);
            this.trackBarHue.Value = (int)hue;

            // Get current light value
            double light = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_LIGHT);
            this.trackBarLight.Value = (int)light;

            // Get current saturation value
            double saturation = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_SATURATION);
            this.trackBarSaturation.Value = (int)saturation;

            // Get current auto exposure mode
            if (0 == m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATWBALANCE))
            {
                this.comboBoxAWB.SelectedIndex = 0;
                EnableAutoWhiteBalance(false);
            }
            else
            {
                this.comboBoxAWB.SelectedIndex = 1;
                EnableAutoWhiteBalance(true);
            }

            UpdataColorTemperature();
        }

        #endregion


        #region event
        private void comboBoxAWB_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (!m_helperCamera.IsOpened())
                return;

            int index = this.comboBoxAWB.SelectedIndex;

            int step = 0;
            int minValue = 0;
            int maxValue = 0;

            // Determine whether it is a continuous auto white balance or a single auto white balance
            if (0 != index && m_helperCamera.GetCapaRange((int) TUCAM_IDCAPA.TUIDC_ATWBALANCE, ref minValue, ref maxValue, ref step))
            {
                index = (maxValue > 1) ? 2 : 1;
            }

            // Enable auto white balance before turning on the timer
            m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATWBALANCE, index);
            EnableAutoWhiteBalance(0 == index ? false : true);

            if (0 != index)
                return;

            // Get current gain red value
            double gainRed = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 1);
            this.trackBarRed.Value = (int)gainRed;

            // Get current gain green value
            double gainGreen = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 2);
            this.trackBarGreen.Value = (int)gainRed;

            // Get current gain blue value
            double gainBlue = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 3);
            this.trackBarBlue.Value = (int)gainBlue;

            // Update the color temperature value
            UpdataColorTemperature();
        }

        private void trackBarRed_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarRed.Value;

            this.textBoxRed.Text = nPos + "";

            // Can only be set during manual white balance
            if (null != m_helperCamera && 0 == m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATWBALANCE))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, (double)nPos, 1);
                UpdataColorTemperature();
            }
        }

        private void trackBarGreen_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarGreen.Value;

            this.textBoxGreen.Text = nPos + "";

            // Can only be set during manual white balance
            if (null != m_helperCamera && 0 == m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATWBALANCE))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, (double)nPos, 2);
                UpdataColorTemperature();
            }
        }

        private void trackBarBlue_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarBlue.Value;

            this.textBoxBlue.Text = nPos + "";

            // Can only be set during manual white balance
            if (null != m_helperCamera && 0 == m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATWBALANCE))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, (double)nPos, 3);
                UpdataColorTemperature();
            }
        }

        private void trackBarColorTemp_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarColorTemp.Value;

            // Can only be set during manual white balance
            if (null != m_helperCamera && 0 == m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATWBALANCE))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_CLRTEMPERATURE, (double)nPos);

                // Get current gain red value
                double gainRed = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 1);
                this.trackBarRed.Value = (int)gainRed;

                // Get current gain green value
                double gainGreen = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 2);
                this.trackBarGreen.Value = (int)gainGreen;


                // Get current gain blue value
                double gainBlue = m_helperCamera.GetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, 3);
                this.trackBarBlue.Value = (int)gainBlue;

            }
        }

        private void trackBarSaturation_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarSaturation.Value;

            this.textBoxSaturation.Text = nPos + "";

            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_SATURATION, (double)nPos);
            }
        }

        private void trackBarHue_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarHue.Value;

            this.textBoxHue.Text = nPos + "";

            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_HUE, (double)nPos);
            }
        }

        private void trackBarLight_Scroll(object sender, EventArgs e)
        {
            int nPos = this.trackBarLight.Value;

            this.textBoxLight.Text = nPos + "";

            if (null != m_helperCamera)
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_LIGHT, (double)nPos);
            }
        }

        private void buttonLive_Click(object sender, EventArgs e)
        {
            if (!m_helperCamera.IsOpened())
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


        private void button1_Click(object sender, EventArgs e)
        {
            if (!m_helperCamera.IsOpened())
            {
                return;
            }

            double propValue = 0.0;

            // Set default gain red value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, ref propValue, 1))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, propValue, 1);
            }

            // Set default gain green value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, ref propValue, 2))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, propValue, 2);
            }

            // Set default gain blue value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, ref propValue, 3))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_CHNLGAIN, propValue, 3);
            }

            // Set default light value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_LIGHT, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_LIGHT, propValue);
            }

            // Set default saturation value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_SATURATION, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_SATURATION, propValue);
            }

            // Set default hue value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_HUE, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_HUE, propValue);
            }

            // Set default light value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_LIGHT, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_LIGHT, propValue);
            }

            // Set default saturation value
            if (m_helperCamera.GetPropDefaultValue((int)TUCAM_IDPROP.TUIDP_SATURATION, ref propValue))
            {
                m_helperCamera.SetPropValue((int)TUCAM_IDPROP.TUIDP_SATURATION, propValue);
            }

            int capaValue = 0;

            // Set default white balance
            if (m_helperCamera.GetCapaDefaultValue((int)TUCAM_IDCAPA.TUIDC_ATWBALANCE, ref capaValue))
            {
                m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_ATWBALANCE, capaValue);
            }

            UpdateValue();
        }
        #endregion

    }
}
