using ROISetting.Module;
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

namespace ROISetting
{
    public partial class PanelROI : UserControl
    {
        HelperCamera m_helperCamera;
        int m_startX, m_startY, m_Width, m_Height;
        TUCAM_ROI_ATTR m_lastROI;
        public PanelROI()
        {
            InitializeComponent();
        }

        protected override void OnLoad(EventArgs e)
        {
            base.OnLoad(e);
            m_lastROI.bEnable = false;
            m_lastROI.nHOffset = int.Parse(this.textBoxStartX.Text);
            m_lastROI.nVOffset = int.Parse(this.textBoxStartY.Text);
            m_lastROI.nWidth = int.Parse(this.textBoxWidth.Text);
            m_lastROI.nHeight = int.Parse(this.textBoxHeight.Text);
        }

        private void updateValue()
        {

        }

        public void setCameraHelper(HelperCamera helperCamera)
        {
            this.m_helperCamera = helperCamera;
        }

        #region UI
        private void EnablePanelROI(bool isRoi)
        {
            var enabled = (null == m_helperCamera) || (!m_helperCamera.IsOpened()) ? false : !isRoi;

            this.LabelStartX.Enabled = enabled;
            this.LabelStartY.Enabled = enabled;
            this.labelWidth.Enabled = enabled;
            this.labelHeight.Enabled = enabled;

            this.textBoxStartX.Enabled = enabled;
            this.textBoxStartY.Enabled = enabled;
            this.textBoxWidth.Enabled = enabled;
            this.textBoxHeight.Enabled = enabled;
        }

        private void EnablePanel(bool forceEnabled, bool forced)
        {
            var enabled = (null == m_helperCamera) || (!m_helperCamera.IsOpened()) ? false : true;
            enabled = forced ? forceEnabled : enabled;

            this.LabelStartX.Enabled = enabled;
            this.LabelStartY.Enabled = enabled;
            this.labelWidth.Enabled = enabled;
            this.labelHeight.Enabled = enabled;

            this.textBoxStartX.Enabled = enabled;
            this.textBoxStartY.Enabled = enabled;
            this.textBoxWidth.Enabled = enabled;
            this.textBoxHeight.Enabled = enabled;
        }

        private void UpdateValue()
        {
            if (m_helperCamera == null)
            {
                return;
            }

            this.buttonLive.Text = m_helperCamera.IsCapturing() ? "Stop" : "Live";

            TUCAM_ROI_ATTR attr;
            attr.bEnable = false;
            attr.nHOffset = 0;
            attr.nVOffset = 0;
            attr.nWidth = 0;
            attr.nHeight = 0;
            m_helperCamera.GetROI(ref attr);

            if (attr.bEnable)
            {
                m_Width = attr.nWidth;
                m_Height = attr.nHeight;
                m_startX = attr.nHOffset;
                m_startY = attr.nVOffset;
                this.buttonSetROI.Text = "Set Full";
            }
            else
            {
                this.buttonSetROI.Text = "Set ROI";
            }
        }
        #endregion

        #region button click event

        private void buttonLive_Click(object sender, EventArgs e)
        {
            if (this.m_helperCamera == null)
            {
                return;
            }

            EnablePanel(false, true);

            if (this.m_helperCamera.IsCapturing())
            {
                this.m_helperCamera.StopCapturing();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_STOP, 0, 0);
            }
            else
            {
                this.m_helperCamera.StartCapturing();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_START, 0, 0);
            }

            UpdateValue();
            EnablePanel(true, true);

            //get current roi attribute
            TUCAM_ROI_ATTR roiAttr;
            roiAttr.bEnable = false;
            roiAttr.nHOffset = 0;
            roiAttr.nVOffset = 0;
            roiAttr.nWidth = 0;
            roiAttr.nHeight = 0;
            m_helperCamera.GetROI(ref roiAttr);
            EnablePanelROI(roiAttr.bEnable);
        }

        private void buttonSetROI_Click(object sender, EventArgs e)
        {

            if (null == m_helperCamera)
            {
                return;
            }

            EnablePanel(false, true);
            updateROIValue();
            bool isLiving = m_helperCamera.IsCapturing();

            if (isLiving)
            {
                m_helperCamera.StopCapturing();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_STOP, 0, 0);
            }

            TUCAM_ROI_ATTR roiAttr;
            roiAttr.bEnable = false;
            roiAttr.nHOffset = 0;
            roiAttr.nVOffset = 0;
            roiAttr.nWidth = 0;
            roiAttr.nHeight = 0;
            m_helperCamera.GetROI(ref roiAttr);

            if (roiAttr.bEnable)
            {
                roiAttr.bEnable = false;
                m_helperCamera.SetROI(roiAttr);
            }
            else
            {
                roiAttr.bEnable = true;
                roiAttr.nHOffset = m_startX;
                roiAttr.nVOffset = m_startY;
                roiAttr.nWidth = m_Width;
                roiAttr.nHeight = m_Height;

                m_helperCamera.SetROI(roiAttr);
                m_helperCamera.GetROI(ref m_lastROI);
            }

            if (isLiving)
            {
                this.m_helperCamera.StartCapturing();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_START, 0, 0);
            }

            UpdateValue();
            EnablePanel(true, true);
            EnablePanelROI(roiAttr.bEnable);
        }

        void updateROIValue()
        {
            m_Width = int.Parse(this.textBoxWidth.Text);
            m_Height = int.Parse(this.textBoxHeight.Text);
            m_startX = int.Parse(this.textBoxStartX.Text);
            m_startY = int.Parse(this.textBoxStartY.Text);
        }
        #endregion
    }
}
