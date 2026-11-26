using ImageSaving.Module;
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

namespace ImageSaving
{
    public partial class ImageSaving : Form
    {
        HelperCamera m_helperCamera;
        PanelDraw m_panelDraw;
        PanelSave m_panelSave;

        public ImageSaving()
        {
            InitializeComponent();
            InitCamera();
            init();
            UpdateTitle();
        }

        private void InitCamera()
        {
            m_helperCamera = new HelperCamera();
            String currentDirectory = System.IO.Directory.GetCurrentDirectory();
            IntPtr currentDirectoryPtr = Marshal.StringToHGlobalAnsi(currentDirectory);
            HelperCamera.InitApi(currentDirectoryPtr);

            if (!m_helperCamera.OpenByIndex())
            {
                MessageBox.Show("open camera failure");
            }
        }
        protected override void OnFormClosed(FormClosedEventArgs e)
        {
            base.OnFormClosed(e);
            if (null != m_helperCamera)
            {
                m_helperCamera.Close();
            }
        }

        private void init()
        {
            this.Size = new Size(1130, 800);

            m_panelSave = new PanelSave();
            m_panelSave.Location = new Point(0, 0);
            m_panelSave.Size = new Size(310, 426);
            this.Controls.Add(m_panelSave);
            m_panelSave.SetHelperCameraPointer(m_helperCamera);
            m_panelSave.EnablePanel();
            m_panelSave.UpdateParameterRange();
            m_panelSave.UpdateValue();

            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(800, 800);
            m_panelDraw.Location = new Point(310, 0);
            this.Controls.Add(m_panelDraw);
            m_panelDraw.SetHelperCameraPointer(m_helperCamera);

        }

        private void UpdateTitle()
        {
            if (null != m_helperCamera)
            {
                string name = "";
                m_helperCamera.GetInfo((int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref name);

                //get serial number
                string value = "";
                m_helperCamera.ReadSN(ref value);

                this.Text = name + ((string.Empty == value) ? "" : "[" + value + "]");
            }
        }
    }
}
