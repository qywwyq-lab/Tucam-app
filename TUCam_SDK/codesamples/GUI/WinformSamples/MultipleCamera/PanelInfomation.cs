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
using TUCAMERA;

namespace SingleCamera
{
    public partial class PanelInfomation : UserControl
    {
        HelperCamera m_helperCamera;
        public PanelInfomation()
        {
            InitializeComponent();


        }

        private void UserControl1_Load(object sender, EventArgs e)
        {

        }

        public void setHelperCamera(HelperCamera helperCamera)
        {
            m_helperCamera = helperCamera;
        }

        public void EnumerateCameras()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            this.comboBoxCameraList.ResetText();
            int count = HelperCamera.GetNumberCameras();

            // Get cmaera name string insert combobox 
            for (int i = 0; i < count; ++i)
            {
                string name = "";
                HelperCamera.GetInfoEx(i, (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref name);
                this.comboBoxCameraList.Items.Add(name);
            }

            if (count > 0)
                this.comboBoxCameraList.SelectedIndex = 0;

            EnablePanel();
        }


        void EnablePanel()
        {
            bool enabled = (0 == comboBoxCameraList.Items.Count || null == m_helperCamera) ? false : true;

            this.OpenButton.Enabled = enabled;
            int index = this.comboBoxCameraList.SelectedIndex;
            enabled = m_helperCamera.IsOpened() ? true : false;

            this.labelSN.Enabled = enabled;
            this.labelSNValue.Enabled = enabled;

            this.labelFirmware.Enabled = enabled;
            this.labelFMValue.Enabled = enabled;

            this.busVersion.Enabled = enabled;
            this.BUSType.Enabled = enabled;
        }

        void UpdateValues()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            if (!m_helperCamera.IsOpened())
            {
                this.labelSN.Text = "";
                this.labelFirmware.Text = "";
                this.busVersion.Text = "";
                return;
            }

            //Get serial number
            string value = "";
            m_helperCamera.ReadSN(ref value);
            this.labelSNValue.Text = value;

            //Get the camera firmware version
            m_helperCamera.GetInfo((int)TUCAM_IDINFO.TUIDI_VERSION_FRMW, ref value);
            this.labelFMValue.Text = value;

            //Get the camera Interface type
            string interfaceType = "";
            m_helperCamera.GetInterfaceType(ref interfaceType, ref value);
            this.BUSType.Text = interfaceType;
            this.busVersion.Text = value;
        }

        private void OpenButton_Click(object sender, EventArgs e)
        {
            if (0 == this.comboBoxCameraList.Items.Count || null == m_helperCamera)
            {
                return;
            }

            if (m_helperCamera.IsOpened())
            {
                m_helperCamera.Close();
                this.comboBoxCameraList.Enabled = true;
                this.OpenButton.Text = "Open";
                EnablePanel();
                UpdateValues();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAMERA_CLOSE, 0, 0);
                return;
            }

            //Open the camera by selected index
            int index = this.comboBoxCameraList.SelectedIndex;
            if (m_helperCamera.OpenByIndex(index))
            {
                this.comboBoxCameraList.Enabled = false;
                this.OpenButton.Text = "Close";
                EnablePanel();
                UpdateValues();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAMERA_OPEN, 0, 0);
            }
        }
    }
}
  