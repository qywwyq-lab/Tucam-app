using ImageProcessingAdjustment.Module;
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

namespace ImageProcessingAdjustment
{
    public partial class ImageProcessingAdjustment : Form
    {
        HelperCamera m_helperCamera;
        PanelDraw m_panelDraw;
        PanelImage m_panelImage;

        public ImageProcessingAdjustment()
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

            m_panelImage = new PanelImage();
            m_panelImage.Location = new Point(0, 0);
            m_panelImage.Size = new Size(310, 426);
            this.Controls.Add(m_panelImage);
            m_panelImage.SetHelperCameraPointer(m_helperCamera);
            m_panelImage.UpdateParameterRange();
            m_panelImage.UpdateValue();


            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(800, 800);
            m_panelDraw.Location = new Point(310, 0);
            this.Controls.Add(m_panelDraw);
            m_panelDraw.SetHelperCameraPointer(m_helperCamera);

            string model = "";
            HelperCamera.GetInfoEx(0, (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref model);
            this.Text = model;
        }
    }
}
