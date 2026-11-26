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
using Trigger.Module;

namespace Trigger
{
    public partial class Trigger : Form
    {
        PannelTrigger m_pannelTrigger;
        PanelTriggerOut m_panelTriggerOut;
        PanelDraw m_panelDraw;
        HelperCamera m_helperCamera;
        HelperTrigger m_helperTrigger;
        Timer m_fpsTimer;

        public Trigger()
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

            m_helperTrigger = new HelperTrigger(m_helperCamera.GetHandleParameter());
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

            m_pannelTrigger = new PannelTrigger();
            m_pannelTrigger.Location = new Point(0, 0);
            m_pannelTrigger.Size = new Size(300, 307);
            this.Controls.Add(m_pannelTrigger);
            m_pannelTrigger.setCameraHelper(m_helperCamera);
            m_pannelTrigger.setTriggerHelper(m_helperTrigger);
            m_pannelTrigger.EnablePanel();
            m_pannelTrigger.UpdateParameterRange();
            m_pannelTrigger.UpdateValue();

            m_panelTriggerOut = new PanelTriggerOut();
            m_panelTriggerOut.Location = new Point(0, 307);
            m_panelTriggerOut.Size = new Size(300, 256);
            this.Controls.Add(m_panelTriggerOut);
            m_panelTriggerOut.setCameraHelper(m_helperCamera);
            m_panelTriggerOut.setTriggerHelper(m_helperTrigger);
            m_panelTriggerOut.EnablePanel();
            m_panelTriggerOut.UpdateParameterRange();
            m_panelTriggerOut.UpdateValue();


            m_panelDraw = new PanelDraw();
            m_panelDraw.Size = new Size(800, 800);
            m_panelDraw.Location = new Point(300, 0);
            this.Controls.Add(m_panelDraw);
            m_panelDraw.SetHelperCameraPointer(m_helperCamera);

            updateFPS();
        }

        protected override void WndProc(ref System.Windows.Forms.Message m)
        {
            switch (m.Msg)
            {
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
            m_panelDraw.RefreshPictureBox();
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
