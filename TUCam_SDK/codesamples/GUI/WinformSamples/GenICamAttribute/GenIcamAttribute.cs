using GenICamAttribute.Module;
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

namespace GenICamAttribute
{
    public partial class GenIcamAttribute : Form
    {
        PanelAttribute m_panelAttribute;
        PanelDraw m_panelDraw;
        HelperCamera m_helperCamera;
        public GenIcamAttribute()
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
            this.Size = new Size(1150, 800);

            m_panelAttribute = new PanelAttribute();
            m_panelAttribute.Location = new Point(0, 0);
            m_panelAttribute.Size = new Size(360, 426);
            this.Controls.Add(m_panelAttribute);
            m_panelAttribute.SetHelperCameraPointer(m_helperCamera);

            /*m_panelAttribute.EnablePanel();
            m_panelAttribute.UpdateParameterRange();
            m_panelAttribute.UpdateValue()*/;

            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(750, 800);
            m_panelDraw.Location = new Point(360, 0);
            this.Controls.Add(m_panelDraw);
            m_panelDraw.SetHelperCameraPointer(m_helperCamera);

            string model = "";
            HelperCamera.GetInfoEx(0, (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref model);
            this.Text = "GenICamAttribute " + model;

        }
    }
}
