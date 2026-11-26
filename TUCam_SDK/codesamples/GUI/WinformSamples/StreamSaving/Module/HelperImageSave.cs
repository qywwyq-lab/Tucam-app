using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using TUCAMERA;

namespace StreamSaving.Module
{
    public class HelperImageSave
    {
        protected IntPtr m_parentWindow;
        protected bool m_isSaving;
        protected int m_count;
        protected int m_times;
        protected int m_format;
        protected int m_frames;
        protected int m_stacks;
        protected string m_path;
        protected string m_name;

        protected TUCAM_OPEN m_opCam;

        public HelperImageSave() { }
        public HelperImageSave(TUCAM_OPEN opCam, IntPtr parentWindow)
        {
            m_opCam = opCam;
            m_parentWindow = parentWindow;
            m_count = 0;
            m_path = ".\\";
            m_name = "TU";
            m_times = 0;
            m_frames = 1;
            m_stacks = 1;
            m_isSaving = false;
            m_format = (int)TUIMG_FORMATS.TUFMT_TIF;
            initParameters();
        }

        protected void initParameters()
        {
            string model = "";
            TUCAM_VALUE_INFO valInfo;
            valInfo.nID = (int)TUCAM_IDINFO.TUIDI_CAMERA_MODEL;
            valInfo.nTextSize = 0;
            valInfo.nValue = 0;
            valInfo.pText = IntPtr.Zero;

            TUCAMERA.TUCamera.TUCAM_Dev_GetInfo(m_opCam.hIdxTUCam, ref valInfo);
            model = Marshal.PtrToStringAnsi(valInfo.pText);

            m_name = "TU";
            m_path = System.Environment.CurrentDirectory + "\\" + model;
            m_frames = 1;
            m_stacks = 1;
        }


        public bool isSaving() { return m_isSaving; }
        public int getFormat() { return m_format; }
        public int getframes() { return m_frames; }
        public int getStacks() { return m_stacks; }
        public int getSaveNums() { return m_count; }
        public string getPath() { return m_path; }
        public string getName() { return m_name; }

        public void setFormat(int format)
        {
            if ((int)TUIMG_FORMATS.TUFMT_TIF != format && (int)TUIMG_FORMATS.TUFMT_RAW != format)
            {
                return;
            }
            m_format = format;
        }

        public void setFrames(int frames =1){  m_frames = Math.Max(1, frames);  }

        public void setStacks(int stacks = 1) { m_stacks = Math.Max(1, stacks); }

        public void setPath(string path) { m_path = path == string.Empty ? ".\\" : path; }

        public void setName(string name) { m_name = name == string.Empty ? ".\\" : name; }

        public void setHandleParameter(TUCAM_OPEN open) { m_opCam = open; }

        public void startSaving()
        {
            m_times++;
            m_count = 0;
            m_isSaving = true;
        }

        public void stopSaving()
        {

        }

        public bool savingFrame(TUCAM_FRAME frame)
        {
            TUCAM_FRAME framSave;
            TUCAM_FILE_SAVE fileSave;

            string fileName = m_path + "\\" + m_name + m_times + "_" + (m_count + 1);

            fileSave.nSaveFmt = m_format;
            fileSave.pFrame = Marshal.AllocHGlobal(Marshal.SizeOf(frame));
            Marshal.StructureToPtr(frame, fileSave.pFrame, true);
            fileSave.pstrSavePath = Marshal.StringToHGlobalAnsi(fileName);

            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_File_SaveImage(m_opCam.hIdxTUCam, fileSave))
            {
                return false;
            }
            m_count++;

            if (m_count >= m_frames)
            {
                m_isSaving = false;
                TUCamera.PostMessage(m_parentWindow, HelperCamera.SAVE_STOP, 0, 0);
            }
            return true;
        }
    }
}
