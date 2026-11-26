using ColorAdjustment.Module;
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

namespace ColorAdjustment
{
    public partial class ColorAdjustment : Form
    {
        HelperCamera m_helperCamera;
        PanelDraw m_panelDraw;
        PanelColor m_panelColor;
        public ColorAdjustment()
        {
            InitializeComponent();
            InitCamera();
            init();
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

            m_panelColor = new PanelColor();
            m_panelColor.Location = new Point(0, 0);
            m_panelColor.Size = new Size(300, 372);
            this.Controls.Add(m_panelColor);
            m_panelColor.SetHelperCameraPointer(m_helperCamera);
            m_panelColor.UpdateParameterRange();
            m_panelColor.UpdateValue();
            m_panelColor.EnablePanel();

            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(800, 800);
            m_panelDraw.Location = new Point(300, 0);
            this.Controls.Add(m_panelDraw);
            m_panelDraw.SetHelperCameraPointer(m_helperCamera);

            string model = "";
            HelperCamera.GetInfoEx(0, (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref model);
            this.Text = model;
        }
    }
}
