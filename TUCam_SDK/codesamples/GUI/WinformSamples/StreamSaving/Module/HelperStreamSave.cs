using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Forms;
using TUCAMERA;
using System.IO;
using System.Runtime.InteropServices;

namespace StreamSaving.Module
{
    public class HelperStreamSave : HelperImageSave
    {
        int m_lastCount;
        int m_stackCount;

        int m_width;
        int m_height;
        int m_channels;
        int m_elemBytes;

        Thread m_threadSaved;        // The save to disk thread pointer
        HelperQueue m_helperQueue;    // The helper queue object pointer

        TUCAM_FRAME m_saveFrame;

        public HelperStreamSave(TUCAM_OPEN openCam , IntPtr parentWindow)
        {
            m_opCam = openCam;
            m_helperQueue = null;
            m_threadSaved = null;
            m_stackCount = 0;
            m_lastCount = 0;
            m_width = 0;
            m_height = 0;
            m_channels = 1;
            m_elemBytes = 1;
            m_parentWindow = parentWindow;
            initParameters();
        }

        public void startSaving()
        {
            m_times++;
            m_count = 0;
            m_isSaving = true;

            CreateMultiFile();

            // Create the thread of save to disk  
            m_threadSaved = new Thread(new ParameterizedThreadStart(runSavedToDisk));
            m_threadSaved.Start(this);
        }

    public void SetFrameInfo(int width, int height, int channels, int elemBytes)
    {
        m_width = width;
        m_height = height;
        m_channels = channels;
        m_elemBytes = elemBytes;
    }

    public bool CreateMultiFile(bool init = true)
        {
            string captureName;

            m_stackCount = 0;

            if ((int)TUIMG_FORMATS.TUFMT_TIF == m_format)
            {
                captureName = string.Format("{0}_{1}.tif", m_times, m_count);
            }
            else if (((int)TUIMG_FORMATS.TUFMT_RAW == m_format) && (m_stacks > 1))
            {
                m_lastCount = m_count;
                //sprintf_s(captureName, "%02d_%02d-stack_%d-w_%d-h_%d-Mono%d.raw", m_times, m_count, m_stacks, m_width, m_height, 2 == m_elemBytes ? 16 : 8);
                captureName = string.Format("{0}_{1}-stack_{2}-w_{3}-h_{4}-Mono{5}.raw", m_times, m_count, m_stacks, m_width, m_height, 2 == m_elemBytes ? 16 : 8);
            }
            else
            {
                //sprintf_s(captureName, "%02d_%02d-w_%d-h_%d-Mono%d.raw", m_times, m_count, m_width, m_height, 2 == m_elemBytes ? 16 : 8);
                captureName = string.Format("{0}_{1}-w_{2}-h_{3}-Mono{4}.raw", m_times, m_count,  m_width, m_height, 2 == m_elemBytes ? 16 : 8);

            }

            var filePath = m_path + "\\" + m_name + "_" + captureName;

            if (init)
            {                
                bool create = TUCamera.Init_MultiFile(Marshal.StringToHGlobalAnsi(filePath), m_width, m_height, m_channels, 2 == m_elemBytes ? 16 : 8, m_stacks);
            }
            else
            {
                TUCamera.Open_MultiFile(Marshal.StringToHGlobalAnsi(filePath));
            }
            return true;
        }

    public void DestroyMultiFile(bool unInit = true)
        {
            if (unInit)
            {
                 TUCamera.Uninit_MultiFile();
            }
            else
            {
                TUCamera.Close_MultiFile();
            }

            if (((int)TUIMG_FORMATS.TUFMT_RAW == m_format) && m_stackCount > 1 && (m_stackCount != m_stacks))
            {
                string newName = "";
                string oldName = "";

                oldName = string.Format("{0:2d}_{1:2d}-stack_w_{3}-h_{4}-Mono{5}.raw", m_times, m_lastCount, m_stacks, m_width, m_height, 2 == m_elemBytes ? 16 : 8);
                newName = string.Format("{0:2d}_{1:2d}-stack_w_{3}-h_{4}-Mono{5}.raw", m_times, m_lastCount, m_stackCount, m_width, m_height, 2 == m_elemBytes ? 16 : 8);

                var oldPath = m_path + "\\" + m_name + "_" + oldName;
                var newPath = m_path + "\\" + m_name + "_" + newName;
                if (File.Exists(oldName))
                {
                    File.Move(oldName, newName);
                }
            }

        }

    public void StopSaving()
    {
        m_isSaving = false;

        if (null == m_helperQueue)
        {
            m_helperQueue.AbortQueue();
        }

        m_threadSaved.Join();
        m_threadSaved = null;

        DestroyMultiFile();
    }


    public bool SavingFrame(TUCAM_FRAME frame)
    {
        if (!TUCamera.Append_FileBuffer(frame.pBuffer + frame.usHeader, (int)frame.uiImgSize))
        {
            return false;
        }

        ++m_count;
        ++m_stackCount;

        if (m_stacks == m_stackCount)
        {
            DestroyMultiFile(false);
            CreateMultiFile(false);
        }

        // Finished 
        if (m_count >= m_frames)
        {
            m_isSaving = false;

            if (null != m_parentWindow)
            {
                Console.WriteLine("save stop");
                TUCamera.PostMessage(m_parentWindow, HelperCamera.SAVE_STOP, 0, 0);
            }
        }
        return true;
    }


    public void SetHelperQueuePointer(HelperQueue helperQueue) { m_helperQueue = helperQueue; }

    public void runSavedToDisk(/*void* param*/object obj)
    {
        var helper = obj as HelperStreamSave;
        var helperQueue = helper.m_helperQueue;

        if (null == helper || null == helperQueue)
        {
            return;
        }

        while (helper.isSaving())
        {
            // 1.Get the buffer from the output queue
            var block = helperQueue.GetBlockFromQueueOutput();

            if (block == null)
                continue;

            // 2.Save to disk
            var frame = block.getDataPtr();
            m_saveFrame = (TUCAM_FRAME)Marshal.PtrToStructure(frame, typeof(TUCAM_FRAME));
                
            helper.SavingFrame(m_saveFrame);

            // 3.Delivery block to queue input
            helperQueue.DeliveryBlockToQueueInput(block);
        }
        }
    }
}
