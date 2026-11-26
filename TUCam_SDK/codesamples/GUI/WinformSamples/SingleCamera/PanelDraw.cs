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

namespace SingleCamera
{
    public partial class PanelDraw : UserControl
    {
        HelperDraw m_helperDraw;
        public PanelDraw()
        {
            InitializeComponent();
        }

        public void SetHelperCameraPointer(HelperCamera helperCamera)
        {
            if (null != helperCamera)
            {
                TUCAM_OPEN op = helperCamera.GetHandleParameter();
                m_helperDraw = new HelperDraw(this.pictureBoxDraw.Handle, ref helperCamera.m_opCam);
                m_helperDraw.InitDrawParameter(2048, 2048, 1);

                helperCamera.SetHelperDrawPointer(m_helperDraw);

                UpdateDrawingParameter();

            }
        }

        void UpdateDrawingParameter()
        {
            if (null == m_helperDraw)
            {
                return;
            }

            // Set drawing rect
            Point leftTop = new Point(0,0);
            Size size = new Size(this.pictureBoxDraw.Width, this.pictureBoxDraw.Height);
            m_helperDraw.setDrawWindow(leftTop, size);
        }

        public void RefreshPictureBox()
        {
            if (this.pictureBoxDraw == null)
                return;

            this.pictureBoxDraw.Invalidate();
        }
    }
}
