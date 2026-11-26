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

namespace SingleCamera
{
    public partial class SingleCamera : Form
    {
        PanelInfomation m_panelInfomation;
        PanelControl m_panelControl;
        PanelDraw m_panelDraw;

        HelperCamera m_helperCamera;

        Timer m_fpsTimer;

        public SingleCamera()
        {
            InitializeComponent();
            m_helperCamera = new HelperCamera();

            String currentDirectory = System.IO.Directory.GetCurrentDirectory();
            IntPtr currentDirectoryPtr = Marshal.StringToHGlobalAnsi(currentDirectory);
            HelperCamera.InitApi(currentDirectoryPtr);
            init();
        }

        private void init()
        {
            this.Size = new Size(1130, 800);

            m_panelInfomation = new PanelInfomation();
            m_panelInfomation.Size = new Size(300, 160);
            m_panelInfomation.Location = new Point(0, 20);
            this.Controls.Add(m_panelInfomation);
            m_panelInfomation.setHelperCamera(m_helperCamera);
            m_panelInfomation.EnumerateCameras();

            m_panelControl = new PanelControl();
            m_panelControl.Size = new Size(300, 254);
            m_panelControl.Location = new Point(0, 170);
            this.Controls.Add(m_panelControl);
            m_panelControl.SetHelperCameraPointer(m_helperCamera);

            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(800, 800);
            m_panelDraw.Location = new Point(300, 0);
            this.Controls.Add(m_panelDraw);
        }

        private void UpdateTitle()
        {

        }

        protected override void WndProc(ref System.Windows.Forms.Message m)
        {
            switch(m.Msg)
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

        private void OnCameraOpen()
        {
            // After open camera, refresh control status 
            m_panelControl.EnablePanel();
            m_panelControl.UpdateParameterRange();
            m_panelControl.UpdateValue();

            m_panelDraw.SetHelperCameraPointer(m_helperCamera);

            UpdateTitle();
        }

        private void onCameraClose()
        {
            m_panelControl.UpdateValue();
            m_panelControl.EnablePanel();

            UpdateTitle();
        }

        private void onCaptureStart()
        {
            startTimer();
        }

        private void onCaptureStop()
        {
            stopTimer();
            m_panelDraw.RefreshPictureBox();            
        }

        private void updateFPS()
        {
            string model = "";
            HelperCamera.GetInfoEx(0, (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref model);

            double fps = m_helperCamera.GetDrawingFrameRate();
            this.Text = string.Format( model + " Fps:{0:f2}", fps);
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

        protected override void OnFormClosing(FormClosingEventArgs e)
        {
            if (null != m_helperCamera)
            {
                m_helperCamera.Close();
                m_helperCamera.UninitApi();
            }
            base.OnFormClosing(e);
        }
    }
}
