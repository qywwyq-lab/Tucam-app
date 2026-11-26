using System;
using System.Collections.Generic;
using System.Drawing;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using TUCAMERA;

namespace ImageProcessingAdjustment.Module
{
    public class HelperDraw
    {
        //HDC m_hDC;                  // draw bitmap DC handle
        //HDRAWDIB m_hDIB;            // draw bitmap DIB handle
        IntPtr m_hDraw;
        TUCAM_OPEN m_opCam;         // the opened camera handle parameter
        TUCAM_DRAW m_drawing;       // the drawing parameter 
        TUCAM_DRAW_INIT m_itDraw;   // draw initialization parameters
        //BITMAPINFOHEADER m_bmpInfo; // bitmap header information

        bool m_enabledDrawing;      // whether is enabled drawing
        PictureBox m_pictureBox;

        Point m_leftTop;
        Size m_size;

        public HelperDraw(IntPtr hDraw, ref TUCAM_OPEN opCam)
        {
            this.m_opCam = opCam;
            this.m_hDraw = hDraw;
            m_enabledDrawing = true;

        }

        public void setDrawWindow(Point leftTop, Size size)
        {
            this.m_leftTop = leftTop;
            this.m_size = size;
        }

        public void DrawingFrame(TUCAM_FRAME frame)
        {
            if (!m_enabledDrawing)
            {
                return;
            }

            //m_drawing.pFrame = frame.pBuffer;
            m_drawing.pFrame = Marshal.AllocHGlobal(Marshal.SizeOf(frame));
            Marshal.StructureToPtr(frame, m_drawing.pFrame, true);

            Point leftTop = new Point();
            Size size = new Size();
            //DrawRect rect;
            GetDrawRect(frame.usWidth, frame.usHeight, ref leftTop, ref size);

            m_drawing.nDstX = leftTop.X;
            m_drawing.nDstY = leftTop.Y;
            m_drawing.nDstWidth = size.Width;
            m_drawing.nDstHeight = size.Height;

            m_drawing.nSrcX = 0;
            m_drawing.nSrcY = 0;
            m_drawing.nSrcWidth = frame.usWidth;
            m_drawing.nSrcHeight = frame.usHeight;
            

            TUCAMRET ret = TUCamera.TUCAM_Draw_Frame(m_opCam.hIdxTUCam, ref m_drawing);
        }

        public bool InitDrawParameter(int width, int height , int channels)
        {
            if (IntPtr.Zero == m_hDraw || IntPtr.Zero == m_opCam.hIdxTUCam)
            {
                return false;
            }

            m_itDraw.hWnd = m_hDraw; ;
            m_itDraw.nWidth = width;
            m_itDraw.nHeight = height;
            m_itDraw.ucChannels = (sbyte)channels;
            m_itDraw.nMode = 0;

            TUCAMRET ret = TUCamera.TUCAM_Draw_Init(m_opCam.hIdxTUCam, m_itDraw);

            return (TUCAMRET.TUCAMRET_SUCCESS == ret) ? true : false;
        }


        void GetDrawRect(int frameWidth, int frameHeight, ref Point leftTop, ref Size size)
        {
                float scaleX = m_size.Width * 1.0f / frameWidth;
                float scaleY = m_size.Height * 1.0f / frameHeight;
                float scale = scaleX > scaleY ? scaleY : scaleX;
                scale = (float) ((int)(scale* 100) / 100.0f);

                if (scale< 1)
                {           
                    size.Width = (int) (scale* frameWidth);
                    size.Height = (int) (scale* frameHeight);
                }
                else
                {
                    size.Width = frameWidth;
                    size.Height = frameHeight;
                }

            size.Width = Math.Max(4, (size.Width >> 2) << 2);
            size.Height = Math.Max(4, (size.Height >> 2) << 2);

            leftTop.X = (m_size.Width - size.Width) >> 1;
            leftTop.Y = (m_size.Height - size.Height) >> 1;
        }


    }
}
