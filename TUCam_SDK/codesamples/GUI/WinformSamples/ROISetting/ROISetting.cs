using ROISetting.Module;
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

namespace ROISetting
{
    public partial class ROISetting : Form
    {
        PanelROI m_panelROI;
        PanelDraw m_panelDraw;
        HelperCamera m_helperCamera;
        int m_cameraIndex;
        Timer m_fpsTimer;

        public ROISetting()
        {
            InitializeComponent();
        }

        protected override void OnLoad(EventArgs e)
        {
            base.OnLoad(e);
            InitCamera();
            init();
            OnCameraOpen();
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
            this.Size = new Size(1100, 800);

            m_panelROI = new PanelROI();
            m_panelROI.Size = new Size(300, 265);
            m_panelROI.Location = new Point(0, 0);
            this.Controls.Add(m_panelROI);
            m_panelROI.setCameraHelper(m_helperCamera);

            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(800, 800);
            m_panelDraw.Location = new Point(300, 0);
            this.Controls.Add(m_panelDraw);
        }

        private void UpdateTitle()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            string cameraName = "";
            m_helperCamera.GetInfo((int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref cameraName);
            this.Text = cameraName;

        }

        protected override void WndProc(ref System.Windows.Forms.Message m)
        {
            switch (m.Msg)
            {
                case HelperCamera.CAMERA_OPEN:
                    OnCameraOpen();
                    break;
                case HelperCamera.CAMERA_CLOSE:
                    onCameraClose();
                    break;
                case HelperCamera.CAPTURE_START:
                    onCaptureStart();
                    break;
                case HelperCamera.CAPTURE_STOP:
                    onCaptureStop();
                    break;
                default:
                    base.WndProc(ref m);
                    break;
            }
        }

        public void OnCameraOpen()
        {
            // After open camera, refresh control status 
            m_panelDraw.SetHelperCameraPointer(m_helperCamera);

            UpdateTitle();
        }

        private void onCameraClose()
        {
            UpdateTitle();
        }

        private void onCaptureStart()
        {
            startTimer();
        }

        private void onCaptureStop()
        {
            m_panelDraw.RefreshPictureBox();
            stopTimer();
        }

        private void updateFPS()
        {
            double fps = m_helperCamera.GetDrawingFrameRate();
            string model = "";
            HelperCamera.GetInfoEx(m_cameraIndex, (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref model);
            this.Text = model + String.Format(" Fps:{0:f2}", fps);
        }

        private void startTimer()
        {
            Timer timer = new Timer();
            timer.Interval = 1000;
            timer.Tick += Timer_Tick;
            timer.Enabled = true;
            timer.Start();
            m_fpsTimer = timer;
        }

        private void stopTimer()
        {
            m_fpsTimer.Stop();
            m_fpsTimer.Tick -= Timer_Tick;
            m_fpsTimer = null;
        }

        private void Timer_Tick(object sender, EventArgs e)
        {
            updateFPS();
        }
    }
}
