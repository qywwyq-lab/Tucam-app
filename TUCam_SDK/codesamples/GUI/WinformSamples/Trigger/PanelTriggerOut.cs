using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using Trigger.Module;
using TUCAMERA;

namespace Trigger
{
    public partial class PanelTriggerOut : UserControl
    {
        HelperCamera m_helperCamera;
        HelperTrigger m_helperTrigger;
        int m_delaySec;
        int m_delayMs;
        int m_delayUs;
        int m_widthSec;
        int m_widthMs;
        int m_widthUs;

        public PanelTriggerOut()
        {
            InitializeComponent();
        }

        public void setCameraHelper(HelperCamera helperCamera)
        {
            m_helperCamera = helperCamera;
        }

        public void setTriggerHelper(HelperTrigger helperTrigger)
        {
            m_helperTrigger = helperTrigger;
        }

        #region ui event
        private void comboBoxPort_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (null == m_helperTrigger)
            {
                return;
            }

            m_helperTrigger.SetPort(this.comboBoxPort.SelectedIndex);
            UpdateValue();
        }

        private void comboBoxKind_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (null == m_helperTrigger)
            {
                return;
            }

            m_helperTrigger.SetKind(this.comboBoxKind.SelectedIndex);
            UpdateValue();
        }

        private void comboBoxEdge_SelectedIndexChanged(object sender, EventArgs e)
        {
            if (null == m_helperTrigger)
            {
                return;
            }

            m_helperTrigger.SetEdgeMode(this.comboBoxEdge.SelectedIndex);
            UpdateValue();
        }

        private void checkBox1_CheckedChanged(object sender, EventArgs e)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_ENABLETRIOUT, this.checkBox1.Checked? 1 : 0);
        }

        private void numericUpDownDelaySec_ValueChanged(object sender, EventArgs e)
        {
            int delaySec = (int)this.numericUpDownDelaySec.Value;
            if (delaySec >= 10)
            {
                m_delaySec = 10;
                m_delayMs = 0;
                m_delayUs = 0;
            }
            long delayTime = m_delaySec * 1000 * 1000 + m_delayMs * 1000 + m_delayUs;
            UpdateDelayTime(delayTime);

            SetDelayTime();            
        }

        private void numericUpDownDelayMs_ValueChanged(object sender, EventArgs e)
        {
            int delayMs = (int)this.numericUpDownDelayMs.Value;
            if (delayMs > 999)
            {
                m_delayMs = 999;
            }
            long delayTime = m_delaySec * 1000 * 1000 + m_delayMs * 1000 + m_delayUs;
            UpdateDelayTime(delayTime);

            SetDelayTime();
        }

        private void numericUpDownDelayUs_ValueChanged(object sender, EventArgs e)
        {
            int delayUs = (int)this.numericUpDownDelayUs.Value;
            if (delayUs > 999)
            {
                m_delayUs = 999;
            }
            long delayTime = m_delaySec * 1000 * 1000 + m_delayMs * 1000 + m_delayUs;
            UpdateDelayTime(delayTime);

            SetDelayTime();
        }

        private void numericUpDownWidthSec_ValueChanged(object sender, EventArgs e)
        {
            int widthSec = (int)this.numericUpDownWidthSec.Value;
            if (widthSec >= 10)
            {
                m_widthSec = 10;
                m_widthMs = 0;
                m_widthUs = 0;
            }
            long widthTime = m_widthSec * 1000 * 1000 + m_widthMs * 1000 + m_widthUs;
            UpdateWidthTime(widthTime);

            SetWidthTime();
        }

        private void numericUpDownWidthMs_ValueChanged(object sender, EventArgs e)
        {
            int widthMs = (int)this.numericUpDownWidthMs.Value;
            if (widthMs > 999)
            {
                m_widthMs = 999;

            }
            long widthTime = m_widthSec * 1000 * 1000 + m_widthMs * 1000 + m_widthUs;
            UpdateWidthTime(widthTime);

            SetWidthTime();
        }

        private void numericUpDownWidthUs_ValueChanged(object sender, EventArgs e)
        {
            int widthUs = (int)this.numericUpDownWidthUs.Value;
            if (widthUs > 999)
            {
                m_widthUs = 999;
            }
            long widthTime = m_widthSec * 1000 * 1000 + m_widthMs * 1000 + m_widthUs;
            UpdateWidthTime(widthTime);

            SetWidthTime();
        }

        private void buttonDelayOk_Click(object sender, EventArgs e)
        {
            SetDelayTime();
        }

        private void buttonWidthOk_Click(object sender, EventArgs e)
        {
            SetWidthTime();
        }
        #endregion

        #region UI Update
        public void EnablePanel()
        {
            bool enabled = (null == m_helperCamera || !m_helperCamera.IsOpened()) ? false : true;
            this.groupBoxTriggerOut.Enabled = enabled;
        }
        public void UpdateValue()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            // Get the current trigger output enable value
            int value = m_helperCamera.GetCapaValue((int)TUCAM_IDCAPA.TUIDC_ENABLETRIOUT);
            this.checkBox1.Checked = value == 0? false : true;

            var trigOut = m_helperTrigger.GetTriggerOutput();

            this.comboBoxPort.SelectedIndex = trigOut.nTgrOutPort;
            this.comboBoxKind.SelectedIndex = m_helperTrigger.GetTriggerKindIndex();
            this.comboBoxEdge.SelectedIndex = trigOut.nEdgeMode;

            UpdateWidthTime(trigOut.nWidth);
            UpdateDelayTime(trigOut.nDelayTm);

            EnabledEdgeMode();
            EnabledDelayTime();
            EnabledWidthTime();
        }
        public void UpdateParameterRange()
        {
            UpdatePortRange();
            UpdateKindRange();
            UpdateEdgeModeRange();

            EnabledEdgeMode();
            EnabledDelayTime();
            EnabledWidthTime();
        }
        void UpdatePortRange()
        {
            List<string> ports = new List<string>();
            m_helperTrigger.GetTriggerOutputPortList(ref ports);

            var count = (int)ports.Count();

            this.comboBoxPort.ResetText();
            this.comboBoxPort.Items.Clear();

            for (int i = 0; i < count; ++i)
            {
                this.comboBoxPort.Items.Add(ports.ElementAt(i));
            }
            SuspendLayout();
            this.comboBoxPort.SelectedIndex = 0;
            ResumeLayout();
        }
        void UpdateKindRange()
        {
            List<string> kinds = new List<string>();
            m_helperTrigger.GetTriggerOutputKindList(ref kinds);

            var count = (int)kinds.Count();

            this.comboBoxKind.ResetText();
            this.comboBoxKind.Items.Clear();

            for (int i = 0; i < count; ++i)
            {
                this.comboBoxKind.Items.Add(kinds.ElementAt(i));
            }
            SuspendLayout();
            this.comboBoxKind.SelectedIndex = 0;
            ResumeLayout();
        }
        void UpdateEdgeModeRange()
        {
            this.comboBoxEdge.ResetText();
            this.comboBoxEdge.Items.Clear();
            this.comboBoxEdge.Items.Add("Falling");
            this.comboBoxEdge.Items.Add("Rising");
            this.comboBoxEdge.SelectedIndex = 0;
        }

        void EnabledEdgeMode()
        {
            bool enabled = (null == m_helperTrigger ? false : true);
            enabled = enabled && (m_helperTrigger.EnabledTriggerOutputEdgeMode() ? true : false);

            this.labelEdge.Enabled = enabled;
            this.comboBoxEdge.Enabled = enabled;
        }
        void EnabledDelayTime()
        {
            bool enabled = (null == m_helperTrigger ? false : true);
            enabled = enabled && (m_helperTrigger.EnabledTriggerOutputDelayTime() ? true : false);

            this.labelDelay.Enabled = enabled;
            this.buttonDelayOk.Enabled = enabled;

            this.labelDSec.Enabled = enabled;
            this.numericUpDownDelaySec.Enabled = enabled;

            this.labelDMs.Enabled = enabled;
            this.numericUpDownDelayMs.Enabled = enabled;

            this.labelDUs.Enabled = enabled;
            this.numericUpDownDelayUs.Enabled = enabled;
        }
        void EnabledWidthTime()
        {
            bool enabled = (null == m_helperTrigger ? false : true);
            enabled = enabled && (m_helperTrigger.EnabledTriggerOutputWidthTime() ? true : false);

            this.labelWidth.Enabled = enabled;
            this.buttonWidthOk.Enabled = enabled;

            this.labelWSec.Enabled = enabled;
            this.numericUpDownWidthSec.Enabled = enabled;

            this.labelWMs.Enabled = enabled;
            this.numericUpDownWidthMs.Enabled = enabled;

            this.labelUs.Enabled = enabled;
            this.numericUpDownWidthUs.Enabled = enabled;
        }

        void SetDelayTime()
        {
            int delayTime = m_delaySec * 1000 * 1000 + m_delayMs * 1000 + m_delayUs;

            if (delayTime > 10000000)
            {
                delayTime = 10000000;
                m_delaySec = 10;
                m_delayMs = 0;
                m_delayUs = 0;
            }

            if (null == m_helperTrigger)
            {
                return;
            }

            m_helperTrigger.SetOutputDelayTime(delayTime);
        }
        void SetWidthTime()
        {
            int widthTime = m_widthSec * 1000 * 1000 + m_widthMs * 1000 + m_widthUs;

            if (widthTime > 10000000)
            {
                widthTime = 10000000;
                m_widthSec = 10;
                m_widthMs = 0;
                m_widthUs = 0;
            }

            if (widthTime < 1)
            {
                widthTime = 1;
                m_widthSec = 0;
                m_widthMs = 0;
                m_widthUs = 1;
            }

            if (null == m_helperTrigger)
            {
                return;
            }

            m_helperTrigger.SetOutputWidthTime(widthTime);
        }

        void UpdateDelayTime(long time)
        {
            m_delaySec = (int)(time / (1000 * 1000)) % 60;
            m_delayMs = (int)(time / 1000) % 1000;
            m_delayUs = (int)(time % 1000);

            this.numericUpDownDelaySec.Value = m_delaySec;
            this.numericUpDownDelayMs.Value = m_delayMs;
            this.numericUpDownDelayUs.Value = m_delayUs;
        }
        void UpdateWidthTime(long time)
        {
            m_widthSec = (int)(time / (1000 * 1000)) % 60;
            m_widthMs = (int)(time / 1000) % 1000;
            m_widthUs = (int)(time % 1000);

            this.numericUpDownWidthSec.Value = m_widthSec;
            this.numericUpDownWidthMs.Value = m_widthMs;
            this.numericUpDownWidthUs.Value = m_widthUs;
        }
        void SuspendLayout()
        {
            this.comboBoxPort.SelectedIndexChanged -= comboBoxPort_SelectedIndexChanged;
            this.comboBoxKind.SelectedIndexChanged -= comboBoxKind_SelectedIndexChanged;
            this.comboBoxEdge.SelectedIndexChanged -= comboBoxEdge_SelectedIndexChanged;
        }

        void ResumeLayout()
        {
            this.comboBoxPort.SelectedIndexChanged += comboBoxPort_SelectedIndexChanged;
            this.comboBoxKind.SelectedIndexChanged += comboBoxKind_SelectedIndexChanged;
            this.comboBoxEdge.SelectedIndexChanged += comboBoxEdge_SelectedIndexChanged;
        }
        #endregion
    }
}
