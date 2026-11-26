using RollingScan.Module;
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

namespace RollingScan
{
    public partial class PanelScan : UserControl
    {
        HelperCamera m_helperCamera;        // camera helper object pointer
        HelperRollingScan m_helperScan;     // 

        public PanelScan()
        {
            InitializeComponent();
        }

        public void SetHelperCameraPointer(HelperCamera helperCamera)
        {
            m_helperCamera = helperCamera;
        }

        public void SetHelperRollingScan(HelperRollingScan helperRollingScan)
        {
            this.m_helperScan = helperRollingScan;
        }

       
        #region update UI

        public void EnablePanel()
        {
            bool enabled = (null == m_helperCamera || !m_helperCamera.IsOpened()) ? false : true;

            this.buttonLive.Enabled = enabled;
            EnableRollingScanPanel(false);
        }

        public void EnableRollingScanPanel(bool enabled)
        {
            this.groupBox1.Enabled = enabled;
        }

        public void UpdateParameterRange()
        {
            UpdateScanModeRange();
            UpdateDirectionRange();
            UpdateSlitHeightRange();
            UpdateLineTimeDelyaRange();
            UpdateDirectionResetRange();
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

        void UpdateScanModeRange()
        {
            if (null == m_helperScan)
            {
                return;
            }

            List<string> modes = new List<string>();
            m_helperScan.GetRollingScanModeList(ref modes);

            var count = (int)modes.Count();
            for (int i = 0; i < count; ++i)
            {
                this.comboBoxStatus.Items.Add(modes[i]);
            }

            this.comboBoxStatus.SelectedIndex = 0;
        }

        void UpdateDirectionRange()
        {
            if (null == m_helperScan)
            {
                return;
            }

            List<string> directions = new List<string>();
            m_helperScan.GetReadoutDirectionList(ref directions);

            var count = (int)directions.Count();
            for (int i = 0; i < count; ++i)
            {
                this.comboBoxStatus.Items.Add(directions[i]);
            }

            this.comboBoxStatus.SelectedIndex = 0;
        }
        void UpdateSlitHeightRange()
        {
            if (null == m_helperScan)
            {
                return;
            }

            var slitHeightAttr = m_helperScan.GetSlitHeightAttr();

            this.trackBarSlitHeight.TickFrequency = 1;
            this.trackBarSlitHeight.SmallChange = slitHeightAttr.nValStep;
            this.trackBarSlitHeight.SetRange(slitHeightAttr.nValMin, slitHeightAttr.nValMax);
        }

        void UpdateLineTimeDelyaRange()
        {
            if (null == m_helperScan)
            {
                return;
            }

            var lineTimeAttr = m_helperScan.GetLineTimeDelayAttr();

            this.trackBarDelay.TickFrequency =1;
            this.trackBarDelay.SetRange(lineTimeAttr.nValMin, lineTimeAttr.nValMax);

            var linetimedelay = m_helperScan.GetLineTimeDelay();
            this.trackBarDelay.Value = linetimedelay;
        }

        void UpdateDirectionResetRange()
        {
            if (null == m_helperScan)
            {
                return;
            }

            List<string> resets = new List<string>();
            m_helperScan.GetReadoutDirectionList(ref resets);

            var count = (int)resets.Count();
            this.comboBoxReset.ResetText();
            for (int i = 0; i < count; ++i)
            {
                this.comboBoxReset.Items.Add(resets[i]);
            }

            this.comboBoxReset.SelectedIndex = 0;
        }

        void EnableRollingScan()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            var scanMode = m_helperScan.GetRollingScanMode();

            bool isDelayMode = ((int)HelperRollingScan.ROLLING_SCAN_MODE.LINE_TIME_DELAY == scanMode ? true : false);
            this.labelDelay.Enabled = isDelayMode;
            this.trackBarDelay.Enabled = isDelayMode;
            this.textBoxDelay.Enabled = isDelayMode;

            bool isSlitHeightMode = ((int)HelperRollingScan.ROLLING_SCAN_MODE.SLIT_HEIGHT == scanMode ? true : false);
            this.labelHeight.Enabled = isSlitHeightMode;
            this.trackBarSlitHeight.Enabled = isSlitHeightMode;
            this.textBoxSlitHeight.Enabled = isSlitHeightMode;

            int imgMode = m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_IMGMODESELECT);
            bool isNonOffMode = (0x05 == imgMode) ? false : true;
            this.labelSpeed.Enabled = isNonOffMode;
            this.textBoxRollingSpeed.Enabled = isNonOffMode;
            this.labelUnit.Enabled = isNonOffMode;

            this.labelDirection.Enabled = isNonOffMode;
            this.comboBoxReadoutDirection.Enabled = isNonOffMode;

            this.labelReset.Enabled = isNonOffMode;
            this.comboBoxReset.Enabled = isNonOffMode;

            if (m_helperScan.GetReadoutDirection() != (int)TUCAM_TRIGGER_READOUTDIR.TUCTD_DOWNUPCYC)
            {
                this.labelReset.Enabled = false;
                this.comboBoxReset.Enabled = false;
            }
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
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_START, 0, 0);
            }

            UpdateLiveButtonText();
        }
    }
}
