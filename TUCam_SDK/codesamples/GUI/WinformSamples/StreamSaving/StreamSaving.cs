using StreamSaving.Module;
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

namespace StreamSaving
{
    public partial class StreamSaving : Form
    {
        PanelSave m_panelSave;
        PanelDraw m_panelDraw;

        HelperCamera m_helperCamera;

        Timer m_fpsTimer;

        public StreamSaving()
        {
            InitializeComponent();
            m_helperCamera = new HelperCamera();

            String currentDirectory = System.IO.Directory.GetCurrentDirectory();
            IntPtr currentDirectoryPtr = Marshal.StringToHGlobalAnsi(currentDirectory);
            HelperCamera.InitApi(currentDirectoryPtr);
            if (!m_helperCamera.OpenByIndex())
            {
                MessageBox.Show("open camera failure");
            }
            init();
        }
        
        private void init()
        {
            this.Size = new Size(1130, 800);

            m_panelSave = new PanelSave();
            m_panelSave.Size = new Size(300, 284);
            m_panelSave.Location = new Point(0, 20);
            this.Controls.Add(m_panelSave);
            m_panelSave.SetHelperCameraPointer(m_helperCamera);
            m_panelSave.UpdateParameterRange();
            m_panelSave.EnablePanel();
            m_panelSave.UpdateValue();

            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(800, 800);
            m_panelDraw.Location = new Point(300, 0);
            this.Controls.Add(m_panelDraw);
            m_panelDraw.SetHelperCameraPointer(m_helperCamera);
        }

        protected override void WndProc(ref System.Windows.Forms.Message m)
        {
            switch (m.Msg)
            {
                case HelperCamera.CAMERA_OPEN:
                    break;
                case HelperCamera.CAMERA_CLOSE:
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

        private void onCaptureStart()
        {
            startTimer();
        }

        private void onCaptureStop()
        {
            stopTimer();
            //m_panelDraw.RefreshPictureBox();
        }

        private void updateFPS()
        {
            string model = "";
            HelperCamera.GetInfoEx(0, (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL, ref model);

            double fps = m_helperCamera.GetDrawingFrameRate();
            this.Text = string.Format(model + " Fps:{0:f2}", fps);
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
