using ImageSaving.Module;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using TUCAMERA;

namespace ImageSaving
{
    public partial class PanelSave : UserControl
    {
        HelperCamera m_helperCamera;
        HelperImageSave m_helperImageSaving;
        string m_saveImagePath = "";

        public PanelSave()
        {
            InitializeComponent();         
        }

        public void SetHelperCameraPointer(HelperCamera helperCamera)
        {
            this.m_helperCamera = helperCamera;
            if (null != m_helperCamera)
            {
                m_helperImageSaving = new HelperImageSave(m_helperCamera.GetHandleParameter(), this.Handle);
                m_helperCamera.SetHelperSavePointer(m_helperImageSaving);
            }
        }

        protected override void OnLoad(EventArgs e)
        {
            base.OnLoad(e);
        }

        #region event

        private void buttonLive_Click(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            if (m_helperCamera.IsCapturing())
            {
                m_helperCamera.StopCapturing();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_STOP, 0, 0);
            }
            else
            {
                m_helperCamera.StartCapturing();
                TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_START, 0, 0);
            }

            UpdateLiveButtonText();

        }

        private void buttonSave_Click(object sender, EventArgs e)
        {
            if (null == m_helperCamera || m_helperImageSaving.isSaving())
            {
                return; 
            }
            int frames = (int)this.numericUpDownFrames.Value;
            string name = this.textBoxName.Text;

            setImageName(name);
            setImageSaveFrames(frames);

            m_saveImagePath = m_helperImageSaving.getPath();
            if (!Directory.Exists(m_saveImagePath))
            {
                Directory.CreateDirectory(m_saveImagePath);
            }

            m_helperImageSaving.startSaving();
            EnablePanel();
            
        }

        private void buttonPath_Click(object sender, EventArgs e)
        {
            SaveFileDialog saveFileDialog = new SaveFileDialog();
            if (this.textBoxPath.Text != "")
            {
                saveFileDialog.InitialDirectory = this.textBoxPath.Text;
            }

            if (saveFileDialog.ShowDialog() == DialogResult.OK)
            {
                var path = saveFileDialog.FileName;
                this.textBoxPath.Text = path;
            }   
        }

        private void setImageSaveFrames(int frames)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            m_helperImageSaving.setFrames(frames);
        }

        private void setImageName(string name)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            m_helperImageSaving.setName(name);
        }
        #endregion

        #region UpdateUI
        private void UpdateLiveButtonText()
        {
            if (null == m_helperCamera)
                return;

            this.buttonLive.Text = m_helperCamera.IsCapturing() ? "Stop" : "Live";
        }

        public void EnablePanel()
        {
            bool enabled = (null == m_helperCamera || !m_helperCamera.IsOpened());
            this.buttonLive.Enabled = !enabled;

            enabled = (null != m_helperImageSaving) ? true : false;
            enabled = enabled && !m_helperImageSaving.isSaving();

            this.groupBox.Enabled = enabled;

        }

        public void UpdateParameterRange() { }

        public void UpdateValue()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            UpdateLiveButtonText();

            if (null == m_helperImageSaving)
            {
                return;
            }
            m_saveImagePath = m_helperImageSaving.getPath();
            string imageName = m_helperImageSaving.getName();
            int frames = m_helperImageSaving.getframes();

            this.textBoxName.Text = imageName;
            this.textBoxPath.Text = m_saveImagePath;
            this.numericUpDownFrames.Value = frames;
        }
        #endregion

        protected override void WndProc(ref Message m)
        {
            if (m.Msg == HelperCamera.SAVE_STOP)
            {
                EnablePanel();
                return;
            }
            base.WndProc(ref m);            
        }
    }
}
