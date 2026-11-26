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
using GenICamAttribute.Module;
using TUCAMERA;

namespace GenICamAttribute
{
    public partial class PanelAttribute : UserControl
    {
        PanelAttributeDevice m_panelAttributeDevice;
        PanelAttributeStream m_panelAttributeStream;
        HelperCamera m_helperCamera;
        TUCAM_ELEMENT node;
        public PanelAttribute()
        {
            InitializeComponent();
            init();
        }

        public void SetHelperCameraPointer(HelperCamera helperCamera)
        {
            this.m_helperCamera = helperCamera;

        }

        void init()
        {
            this.Size = new Size(1100, 800);
            this.tabControl.TabPages.Clear();
        }

        protected override void OnLoad(EventArgs e)
        {
            base.OnLoad(e);
            UpdateVisibleRange();
            InitPanelChildren();
        }



        #region
        void InitPanelChildren()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            TUCAM_OPEN opCam = m_helperCamera.GetHandleParameter();

            this.tabControl.TabPages.Clear();

            // Insert the first page
            if (null == m_panelAttributeDevice)
            {
                m_panelAttributeDevice = new PanelAttributeDevice();
                m_panelAttributeDevice.SetCameraHelperPointer(m_helperCamera);
                TabPage pageDevice = new TabPage("Device Properties");
                pageDevice.Size = new Size(350, 510);
                pageDevice.Controls.Add(m_panelAttributeDevice);
                this.tabControl.TabPages.Add(pageDevice);
            }

            int value = 2;
            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_Capa_GetValue(opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_VISIBILITY, ref value))
            {
                TUCamera.TUCAM_Capa_SetValue(opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_VISIBILITY, 2);

                this.comboBoxVisiable.SelectedIndex = 2;
                m_panelAttributeDevice.SetVisiable(2);
            }
            m_panelAttributeDevice.InitPropertyGridContorl();

            


            //TUCAM_ELEMENT node;
            node.pName = Marshal.StringToHGlobalAuto("Root");            
            if (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_GenICam_ElementAttrNext(opCam.hIdxTUCam, ref node, node.pName, TUXML_DEVICE.TU_CAMERALINK_XML))
            {
                if (null == m_panelAttributeStream)
                {
                    m_panelAttributeStream = new PanelAttributeStream();
                    m_panelAttributeStream.SetCameraHelperPointer(m_helperCamera);
                    TabPage pageStream = new TabPage("Stream Properties");
                    pageStream.Size = new Size(350, 510);
                    pageStream.Controls.Add(m_panelAttributeStream);
                    this.tabControl.TabPages.Add(pageStream);
                }

                //m_panelAttributeStream->InitPropertyGridContorl();
            }

            //    SetTimer(IDT_GET_COUNTER, IDT_SPC_COUNTER, NULL);
        }
        #endregion

        #region updateUI
        public void EnablePanel()
        {
            bool enabled = (null == m_helperCamera || !m_helperCamera.IsOpened()) ? false : true;
            this.buttonLive.Enabled = enabled;
        }

        public void UpdateVisibleRange()
        {
            this.comboBoxVisiable.ResetText();
            this.comboBoxVisiable.Items.Clear();
            this.comboBoxVisiable.Items.Add("Beginner");
            this.comboBoxVisiable.Items.Add("Expert");
            this.comboBoxVisiable.Items.Add("Guru");
            this.comboBoxVisiable.SelectedIndex = 0;
        }

        public void UpdateValue()
        {
            UpdateLiveButtonText();
        }

        public void UpdateLiveButtonText()
        {
            if (null == m_helperCamera)
                return;

            this.buttonLive.Text = m_helperCamera.IsCapturing() ? "Stop" : "Live";
        }
        #endregion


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

        private void comboBoxVisiable_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (null == m_helperCamera || null == m_panelAttributeDevice)
            {
                return;
            }

            TUCAM_OPEN opCam = m_helperCamera.GetHandleParameter();

            int value = comboBoxVisiable.SelectedIndex;
            TUCamera.TUCAM_Capa_SetValue(opCam.hIdxTUCam, (int)TUCAM_IDCAPA.TUIDC_VISIBILITY, value);
            m_panelAttributeDevice.SetVisiable(value);
            m_panelAttributeDevice.UpdateValue();
        }
        #endregion
    }
}
