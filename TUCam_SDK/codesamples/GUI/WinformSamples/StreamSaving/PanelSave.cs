using StreamSaving.Module;
using StreamSaving.Utils;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using TUCAMERA;

namespace StreamSaving
{
    public partial class PanelSave : UserControl
    {
        public static int TUIMG_RAWHEADER = 0x58;
        public static int TUIMG_SAVE_RAWHEADER = 0x400;
        public HelperCamera m_helperCamera;
        public HelperStreamSave m_helperImageSaving;
        public HelperQueue m_helperQueue;
        string m_saveImagePath = "";
        int m_frames;
        int m_stacks;
        int m_buffers;
        public int m_numUnderrun;
        TUCAM_TRIGGER_ATTR m_triAttr;
        public TUCAM_RAWIMG_HEADER m_frame;

        public CallBack mCallback;
        public TUCamera.BUFFER_CALLBACK mBuffCallBack;

        public PanelSave()
        {
            InitializeComponent();         
        }

        public void SetHelperCameraPointer(HelperCamera helperCamera)
        {
            this.m_helperCamera = helperCamera;
            if (null != m_helperCamera)
            {
                m_helperImageSaving = new HelperStreamSave(m_helperCamera.GetHandleParameter(), this.Handle);
                m_helperCamera.SetHelperSavePointer(m_helperImageSaving);
                m_helperQueue = new HelperQueue();

                mCallback = new CallBack();
                mBuffCallBack = mCallback.OnCallbackRawData;

                // Register raw data callback function
                // Stream saving must use this call back function
                m_helperCamera.RegisterCallbackRawData(mBuffCallBack, (IntPtr)GCHandle.Alloc(this));
                GC.KeepAlive(mCallback);
            }
        }

        public void CopyFrame(DataBlock block, TUCAM_RAWIMG_HEADER src)
        {
            var data = block.getDataPtr();
            TUCAM_FRAME dst = (TUCAM_FRAME)Marshal.PtrToStructure(data, typeof(TUCAM_FRAME));

            // Raw data channel value is 1
            dst.ucChannels = 1;
            dst.usHeader = 1024;
            dst.ucDepth = src.ucDepth;
            dst.usWidth = src.usWidth;
            dst.usHeight = src.usHeight;
            dst.ucElemBytes = src.ucElemBytes;
            dst.uiWidthStep = (uint)(dst.usWidth * dst.ucElemBytes * dst.ucChannels);
            dst.uiImgSize = dst.uiWidthStep * dst.usHeight;
            dst.pBuffer = data;

            int fixSrcPos = (int)((dst.uiWidthStep << 1) + TUIMG_SAVE_RAWHEADER);
            int fixDstPos = TUIMG_SAVE_RAWHEADER;

            // Flip and Copy
            fixSrcPos = (int)((src.usHeight - 3) * dst.uiWidthStep + TUIMG_SAVE_RAWHEADER);
            fixDstPos = (int)(fixSrcPos + (dst.uiWidthStep << 1));

            byte[] dest = new byte[src.uiImgSize];
            Marshal.Copy(src.pImgData, dest, 0, (int)src.uiImgSize);
            Marshal.Copy(dest, 0, dst.pBuffer + dst.usHeader, (int)src.uiImgSize);            

            // fix header
            if (dst.uiWidthStep > TUIMG_RAWHEADER)
            {
                byte[] img = new byte[TUIMG_RAWHEADER];
                
                Marshal.Copy(IntPtr.Add(src.pImgData, fixSrcPos), img, 0, TUIMG_RAWHEADER);
                Marshal.Copy(img, 0, dst.pBuffer + dst.usHeader, TUIMG_RAWHEADER);
            }
            Marshal.StructureToPtr(dst, data, true);
        }

        protected override void OnLoad(EventArgs e)
        {
            base.OnLoad(e);
        }

        void StartSaving()
        {
            if (null == m_helperCamera || m_helperImageSaving.isSaving())
            {
                return;
            }
            int frames = (int)this.numericUpDownFrames.Value;
            string name = this.textBoxName.Text;
            int stacks = (int)this.numericUpDownStacks.Value;
            int format = (int)this.comboBoxFormat.SelectedIndex;


            setImageName(name);
            setImageSaveFrames(frames);
            SetImageSaveStacks(stacks);
            setImageSaveFormat(format);

            m_saveImagePath = m_helperImageSaving.getPath();
            if (!Directory.Exists(m_saveImagePath))
            {
                Directory.CreateDirectory(m_saveImagePath);
            }

            // Create helper queue buffer
            var frameBytes = m_helperCamera.GetFrameBytes();
            m_helperQueue.RevokeBuffer();
            if (!m_helperQueue.AllocAndAnnounceBuffer(frameBytes, m_buffers))
            {
                MessageBox.Show("Create memory buffer failed!");
                return;
            }

            m_numUnderrun = 0;

            m_helperImageSaving.SetHelperQueuePointer(m_helperQueue);
            m_helperImageSaving.SetFrameInfo(m_helperCamera.GetFrameWidth(), m_helperCamera.GetFrameHeight(), m_helperCamera.GetFrameChannels(), m_helperCamera.GetFrameElemBytes());
            m_helperImageSaving.startSaving();
            EnablePanel();
        }

        void StopSaving()
        {
            if (null == m_helperImageSaving || !m_helperImageSaving.isSaving())
            {
                return;
            }

            m_helperImageSaving.StopSaving();
            m_helperQueue.RevokeBuffer();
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
            if (null == m_helperImageSaving)
            {
                return;
            }

            if (m_helperImageSaving.isSaving())
            {
                StopSaving();
            }
            else
            {
                StartSaving();
            }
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

        private void setImageSaveFormat(int format)
        {
            int savedFmt = (0 == format) ? (int)TUIMG_FORMATS.TUFMT_TIF : (int)TUIMG_FORMATS.TUFMT_RAW;

                m_helperImageSaving.setFormat(savedFmt);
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

            public void UpdateParameterRange() 
            {
                comboBoxFormat.Items.Add("Tiff");
                comboBoxFormat.Items.Add("Raw");
            }

            public void UpdateValue()
            {
                if (null == m_helperCamera)
                {
                    return;
                }

                m_helperCamera.GetTrigger(ref m_triAttr);
                m_buffers = m_triAttr.nBufFrames;
                numericUpDownBuffers.Value = m_buffers;

                UpdateLiveButtonText();

                if (null == m_helperImageSaving)
                {
                    return;
                }
                m_saveImagePath = m_helperImageSaving.getPath();
                string imageName = m_helperImageSaving.getName();
                int frames = m_helperImageSaving.getframes();
                int stacks = m_helperImageSaving.getStacks();
                int format = m_helperImageSaving.getFormat();

                this.textBoxName.Text = imageName;
                this.textBoxPath.Text = m_saveImagePath;
                this.numericUpDownFrames.Value = frames;

                this.comboBoxFormat.SelectedIndex = format;
                this.numericUpDownStacks.Value = stacks;
            }
            #endregion


        #region event ui
            protected override void WndProc(ref Message m)
            {
                if (m.Msg == HelperCamera.SAVE_STOP)
                {
                    StopSaving();
                    EnablePanel();
                    return;
                }
                base.WndProc(ref m);            
            }

            private void comboBoxFormat_SelectedIndexChanged(object sender, EventArgs e)
            {
                if (null == m_helperImageSaving)
                {
                    return;
                }

                m_helperImageSaving.setFormat(comboBoxFormat.SelectedIndex == 0 ? (int)TUIMG_FORMATS.TUFMT_TIF : (int)TUIMG_FORMATS.TUFMT_RAW);
            }

            private void numericUpDownStacks_ValueChanged(object sender, EventArgs e)
            {
                if (null == m_helperImageSaving)
                {
                    return;
                }
                SetImageSaveStacks((int)numericUpDownStacks.Value);
            }

            private void SetImageSaveStacks(int stacks)
            {
                if (null == m_helperCamera)
                {
                    return;
                }

                // 1.Calculate if the remaining memory is sufficient
                HelperRam ram = new HelperRam();
                var framesBytes = m_helperCamera.GetFrameBytes();
                var keepBytes = ram.GetNeedRamBytes((UInt64)framesBytes, (UInt64)m_buffers);
                var frames4GB = (int)ram.GetFrames(4294967296, (UInt64)framesBytes);   // 4GB
                var framesMax = (int)ram.GetToBeSavedFramesMax((UInt64)framesBytes, (m_helperCamera.IsCapturing() ? keepBytes : (keepBytes << 1)));

                m_stacks = Math.Min(stacks, frames4GB);
                m_stacks = Math.Min(m_stacks, (framesMax >> 1));

                m_helperImageSaving.setStacks(m_stacks);
            }

            private void numericUpDownBuffers_ValueChanged(object sender, EventArgs e)
            {
                SetBufferNumbers((int)numericUpDownBuffers.Value);
            }

            void SetBufferNumbers(int frames)
            {
                if (null == m_helperCamera)
                {
                    return;
                }

                // 1.Data acquisition must be stopped before changing the buffer
                bool isLiving = m_helperCamera.IsCapturing();
                if (isLiving)
                {
                    m_helperCamera.StopCapturing();
                }

                // 2.Calculate if the remaining memory is sufficient
                HelperRam ram = new HelperRam() ;
                var framesBytes = m_helperCamera.GetFrameBytes();
                var keepBytes = ram.GetNeedRamBytes((UInt64)framesBytes, (UInt64)m_stacks);
                var framesMax = (int)ram.GetToBeSavedFramesMax((UInt64)framesBytes, keepBytes);

                m_buffers = Math.Max(frames, 3);
                m_buffers = Math.Min(m_buffers, (framesMax >> 1)); // SDK need buffers and application need buffers

                numericUpDownBuffers.ValueChanged -= numericUpDownBuffers_ValueChanged;
                numericUpDownBuffers.Value = m_buffers;
                numericUpDownBuffers.ValueChanged += numericUpDownBuffers_ValueChanged;

                // 3.Set the buffer numbers into sdk
                m_helperCamera.GetTrigger(ref m_triAttr);
                m_triAttr.nBufFrames = m_buffers;
                m_helperCamera.SetTrigger(m_triAttr);

                // 4.Restore the acquisition status before the change
                if (isLiving)
                {
                    m_helperCamera.StartCapturing();
                }
            }
            #endregion

    }

    public class CallBack
    {
        public void OnCallbackRawData(IntPtr context)
        {
            PanelSave pIn = (PanelSave)GCHandle.FromIntPtr(context).Target;

            if (null == pIn || null == pIn.m_helperCamera || null == pIn.m_helperImageSaving)
            {
                return;
            }

            TUCAM_RAWIMG_HEADER frame;
            // 1.Get the frame from sdk
            if (!pIn.m_helperCamera.GetCallbackRawData(ref pIn.m_frame))
            {
                //pIn.m_helperFps.UpdateFrameRate(false);
                return;
            }

            // 2.Update the call back frame rate
            //pIn.m_helperFps.UpdateFrameRate();

            // 3.Determine whether to save or not
            if (!pIn.m_helperImageSaving.isSaving())
            {
                return;
            }

            // 4.Get the buffer from the input queue
            var block = pIn.m_helperQueue.GetBlockFromQueueInput();
            if (null == block || null == block.getDataPtr())
            {
                // Underrun frame
                ++pIn.m_numUnderrun;
                return;
            }
            
            // 5.Put the copied frame buffer into the output queue
            pIn.CopyFrame(block, pIn.m_frame);

            // 6.Delivery block to queue output
            pIn.m_helperQueue.DeliveryBlockToQueueOutput(block);
        }
    }
}
