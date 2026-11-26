using SingleCamera.Module;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using TUCAMERA;
using SingleCamera;

namespace MultipleCamera
{
    public partial class MultipleCamera : Form
    {
        HelperCamera m_helperCamera;

        List<HelperCamera> m_helperCameras;

        public MultipleCamera()
        {
            InitializeComponent();
            m_helperCamera = new HelperCamera();
            string path = System.Environment.CurrentDirectory;
            HelperCamera.InitApi(Marshal.StringToHGlobalAnsi(path));
        }

        private void buttonOpen_Click(object sender, EventArgs e)
        {
            if (m_helperCameras.Count == 0)
            {
                return;
            }

            int index = this.comboBoxCameras.SelectedIndex;
            IntPtr camera = HelperCamera.s_handles[index];
            if (IntPtr.Zero != camera)
            {
                return;
            }

            HelperCamera helperCamera = new HelperCamera();
            if (helperCamera.OpenByIndex(index))
            {
                m_helperCameras[index] = helperCamera;
                UpdateValue();
                OpenNewCameraWindow(index);
            }
        }

        private void comboBox1_SelectedIndexChanged(object sender, EventArgs e)
        {

        }

        private void buttonSave_Click(object sender, EventArgs e)
        {

        }

        protected override void OnLoad(EventArgs e)
        {
            base.OnLoad(e);
            EnumerateCameras();
            
        }

        void EnumerateCameras()
        {
            if (0 == HelperCamera.GetNumberCameras())
            {
                return;
            }

            m_helperCameras = new List<HelperCamera>();
            //Get the name string insert combobox
            int count = HelperCamera.GetNumberCameras();

            // Get cmaera name string insert combobox 
            for (int i = 0; i < count; ++i)
            {
                string name = "";
                HelperCamera.GetInfoEx(i, (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref name);             
                this.comboBoxCameras.Items.Insert(i, name);
                m_helperCameras.Add(null);
            }

            this.comboBoxCameras.SelectedIndex = 0;

            EnablePanel();
        }

        private void EnablePanel()
        {
            if (HelperCamera.GetNumberCameras() == 0)
            {
                this.buttonOpen.Enabled = false;
                this.buttonSave.Enabled = false;
            }
        }

        private void UpdateValue()
        {

        }

        void OpenNewCameraWindow(int index)
        {
            if (null == m_helperCameras[index])
            {
                return;
            }
            // Create modeless dialog box
            SingleCamera.SingleCamera singleCamera = new SingleCamera.SingleCamera();

            // Find the helper camera object pointer by index 
        singleCamera.setHelperCamera(m_helperCameras[index]);
        singleCamera.setCameraIndex(index);
        singleCamera.Show();
        }
    }
}
