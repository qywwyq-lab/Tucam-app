using GPSSetting.Module;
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

namespace GPSSetting
{
    public partial class GPSSetting : Form
    {
        HelperCamera m_helperCamera;
        PanelGPS m_panelGPS;
        PanelDraw m_panelDraw;
        public GPSSetting()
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

            m_panelGPS = new PanelGPS();
            m_panelGPS.Location = new Point(0, 0);
            m_panelGPS.Size = new Size(300, 372);
            this.Controls.Add(m_panelGPS);
            m_panelGPS.SetHelperCameraPointer(m_helperCamera);
            m_panelGPS.EnablePanel();
            m_panelGPS.UpdateParameterRange();
            m_panelGPS.UpdateValue();


            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(800, 800);
            m_panelDraw.Location = new Point(300, 0);
            this.Controls.Add(m_panelDraw);
            m_panelDraw.SetHelperCameraPointer(m_helperCamera);

        }

        private void UpdateTitle()
        {
            if (null != m_helperCamera)
            {
                string name ="";
                m_helperCamera.GetInfo((int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref name);

                //get serial number
                string value = "";
                m_helperCamera.ReadSN(ref value);

                this.Text = name + ((string.Empty == value) ? "" : "[" + value + "]");
            }
        }
    }
}
