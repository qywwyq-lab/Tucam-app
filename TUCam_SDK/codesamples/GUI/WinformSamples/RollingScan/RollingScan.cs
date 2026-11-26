using RollingScan.Module;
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

namespace RollingScan
{
    public partial class RollingScan : Form
    {
        HelperCamera m_helperCamera;
        HelperRollingScan m_helperScan;
        PanelScan m_panelScan;
        PanelDraw m_panelDraw;

        public RollingScan()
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
            m_helperScan = new HelperRollingScan(m_helperCamera.GetHandleParameter());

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
            this.Size = new Size(1100, 800);

            m_panelScan = new PanelScan();
            m_panelScan.Location = new Point(0, 0);
            m_panelScan.Size = new Size(320, 372);
            this.Controls.Add(m_panelScan);
            m_panelScan.SetHelperCameraPointer(m_helperCamera);
            m_panelScan.SetHelperRollingScan(m_helperScan);
            m_panelScan.EnablePanel();
            m_panelScan.UpdateParameterRange();
            m_panelScan.UpdateValue();


            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(780, 800);
            m_panelDraw.Location = new Point(320, 0);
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
