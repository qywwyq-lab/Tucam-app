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
        int m_cameraIndex;

        Timer m_fpsTimer;

        public SingleCamera()
        {
            InitializeComponent();
            //m_helperCamera = new HelperCamera();

            //String currentDirectory = System.IO.Directory.GetCurrentDirectory();
            //IntPtr currentDirectoryPtr = Marshal.StringToHGlobalAnsi(currentDirectory);
            //HelperCamera.InitApi(currentDirectoryPtr);

            //init();
        }

        public void setHelperCamera(HelperCamera helperCamera)
        {
            m_helperCamera = helperCamera;
        }

        public void setCameraIndex(int index)
        {
            this.m_cameraIndex = index;
        }

        protected override void OnLoad(EventArgs e)
        {
            base.OnLoad(e);
            init();
            OnCameraOpen();
        }

        protected override void OnFormClosed(FormClosedEventArgs e)
        {
            base.OnFormClosed(e);
            this.Controls.Remove(m_panelControl);
            if (null != m_helperCamera)
            {   m_helperCamera.Close();
            }
        }

        private void init()
        {
            this.Size = new Size(1130, 800);

            m_panelInfomation = new PanelInfomation();
            m_panelInfomation.Size = new Size(300, 160);
            m_panelInfomation.Location = new Point(0, 20);
            //this.Controls.Add(m_panelInfomation);
            m_panelInfomation.setHelperCamera(m_helperCamera);
            m_panelInfomation.EnumerateCameras();

            m_panelControl = new PanelControl();
            m_panelControl.Size = new Size(300, 444);
            m_panelControl.Location = new Point(0, 0);
            this.Controls.Add(m_panelControl);
            m_panelControl.SetHelperCameraPointer(m_helperCamera);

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

        public void OnCameraOpen()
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
