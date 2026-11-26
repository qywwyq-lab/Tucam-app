
namespace Trigger
{
    partial class PannelTrigger
    {
        /// <summary> 
        /// 必需的设计器变量。
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary> 
        /// 清理所有正在使用的资源。
        /// </summary>
        /// <param name="disposing">如果应释放托管资源，为 true；否则为 false。</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region 组件设计器生成的代码

        /// <summary> 
        /// 设计器支持所需的方法 - 不要修改
        /// 使用代码编辑器修改此方法的内容。
        /// </summary>
        private void InitializeComponent()
        {
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.buttonDelayOK = new System.Windows.Forms.Button();
            this.buttonSnap = new System.Windows.Forms.Button();
            this.buttonStop = new System.Windows.Forms.Button();
            this.numericUpDownUs = new System.Windows.Forms.NumericUpDown();
            this.numericUpDownMs = new System.Windows.Forms.NumericUpDown();
            this.numericUpDownSec = new System.Windows.Forms.NumericUpDown();
            this.numericUpDownFilter = new System.Windows.Forms.NumericUpDown();
            this.numericUpDownFrames = new System.Windows.Forms.NumericUpDown();
            this.comboBoxEdgeMode = new System.Windows.Forms.ComboBox();
            this.comboBoxExpMode = new System.Windows.Forms.ComboBox();
            this.comboBoxTriggerMode = new System.Windows.Forms.ComboBox();
            this.label6 = new System.Windows.Forms.Label();
            this.labelFilter = new System.Windows.Forms.Label();
            this.labelFrames = new System.Windows.Forms.Label();
            this.labelDUs = new System.Windows.Forms.Label();
            this.labelDMs = new System.Windows.Forms.Label();
            this.labelDelay = new System.Windows.Forms.Label();
            this.labelDSec = new System.Windows.Forms.Label();
            this.labelEdgeMode = new System.Windows.Forms.Label();
            this.labelExpMode = new System.Windows.Forms.Label();
            this.labelTriggerMode = new System.Windows.Forms.Label();
            this.buttonLive = new System.Windows.Forms.Button();
            this.groupBox1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownUs)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownMs)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownSec)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownFilter)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownFrames)).BeginInit();
            this.SuspendLayout();
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.buttonDelayOK);
            this.groupBox1.Controls.Add(this.buttonSnap);
            this.groupBox1.Controls.Add(this.buttonStop);
            this.groupBox1.Controls.Add(this.numericUpDownUs);
            this.groupBox1.Controls.Add(this.numericUpDownMs);
            this.groupBox1.Controls.Add(this.numericUpDownSec);
            this.groupBox1.Controls.Add(this.numericUpDownFilter);
            this.groupBox1.Controls.Add(this.numericUpDownFrames);
            this.groupBox1.Controls.Add(this.comboBoxEdgeMode);
            this.groupBox1.Controls.Add(this.comboBoxExpMode);
            this.groupBox1.Controls.Add(this.comboBoxTriggerMode);
            this.groupBox1.Controls.Add(this.label6);
            this.groupBox1.Controls.Add(this.labelFilter);
            this.groupBox1.Controls.Add(this.labelFrames);
            this.groupBox1.Controls.Add(this.labelDUs);
            this.groupBox1.Controls.Add(this.labelDMs);
            this.groupBox1.Controls.Add(this.labelDelay);
            this.groupBox1.Controls.Add(this.labelDSec);
            this.groupBox1.Controls.Add(this.labelEdgeMode);
            this.groupBox1.Controls.Add(this.labelExpMode);
            this.groupBox1.Controls.Add(this.labelTriggerMode);
            this.groupBox1.Location = new System.Drawing.Point(10, 42);
            this.groupBox1.Margin = new System.Windows.Forms.Padding(5);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(272, 249);
            this.groupBox1.TabIndex = 0;
            this.groupBox1.TabStop = false;
            // 
            // buttonDelayOK
            // 
            this.buttonDelayOK.Location = new System.Drawing.Point(225, 210);
            this.buttonDelayOK.Name = "buttonDelayOK";
            this.buttonDelayOK.Size = new System.Drawing.Size(39, 23);
            this.buttonDelayOK.TabIndex = 3;
            this.buttonDelayOK.Text = "OK";
            this.buttonDelayOK.UseVisualStyleBackColor = true;
            this.buttonDelayOK.Click += new System.EventHandler(this.buttonDelayOK_Click);
            // 
            // buttonSnap
            // 
            this.buttonSnap.Location = new System.Drawing.Point(205, 21);
            this.buttonSnap.Name = "buttonSnap";
            this.buttonSnap.Size = new System.Drawing.Size(50, 23);
            this.buttonSnap.TabIndex = 3;
            this.buttonSnap.Text = "Snap";
            this.buttonSnap.UseVisualStyleBackColor = true;
            this.buttonSnap.Click += new System.EventHandler(this.buttonSnap_Click);
            // 
            // buttonStop
            // 
            this.buttonStop.Location = new System.Drawing.Point(171, 123);
            this.buttonStop.Name = "buttonStop";
            this.buttonStop.Size = new System.Drawing.Size(50, 23);
            this.buttonStop.TabIndex = 3;
            this.buttonStop.Text = "Stop";
            this.buttonStop.UseVisualStyleBackColor = true;
            this.buttonStop.Click += new System.EventHandler(this.buttonStop_Click);
            // 
            // numericUpDownUs
            // 
            this.numericUpDownUs.Location = new System.Drawing.Point(169, 211);
            this.numericUpDownUs.Maximum = new decimal(new int[] {
            999,
            0,
            0,
            0});
            this.numericUpDownUs.Name = "numericUpDownUs";
            this.numericUpDownUs.Size = new System.Drawing.Size(52, 21);
            this.numericUpDownUs.TabIndex = 2;
            this.numericUpDownUs.ValueChanged += new System.EventHandler(this.numericUpDown5_ValueChanged);
            // 
            // numericUpDownMs
            // 
            this.numericUpDownMs.Location = new System.Drawing.Point(111, 211);
            this.numericUpDownMs.Maximum = new decimal(new int[] {
            999,
            0,
            0,
            0});
            this.numericUpDownMs.Name = "numericUpDownMs";
            this.numericUpDownMs.Size = new System.Drawing.Size(52, 21);
            this.numericUpDownMs.TabIndex = 2;
            this.numericUpDownMs.ValueChanged += new System.EventHandler(this.numericUpDown4_ValueChanged);
            // 
            // numericUpDownSec
            // 
            this.numericUpDownSec.Location = new System.Drawing.Point(53, 211);
            this.numericUpDownSec.Maximum = new decimal(new int[] {
            59,
            0,
            0,
            0});
            this.numericUpDownSec.Name = "numericUpDownSec";
            this.numericUpDownSec.Size = new System.Drawing.Size(52, 21);
            this.numericUpDownSec.TabIndex = 2;
            this.numericUpDownSec.ValueChanged += new System.EventHandler(this.numericUpDown3_ValueChanged);
            // 
            // numericUpDownFilter
            // 
            this.numericUpDownFilter.Location = new System.Drawing.Point(102, 161);
            this.numericUpDownFilter.Maximum = new decimal(new int[] {
            1000000,
            0,
            0,
            0});
            this.numericUpDownFilter.Name = "numericUpDownFilter";
            this.numericUpDownFilter.Size = new System.Drawing.Size(65, 21);
            this.numericUpDownFilter.TabIndex = 2;
            this.numericUpDownFilter.ValueChanged += new System.EventHandler(this.numericUpDownFilter_ValueChanged);
            // 
            // numericUpDownFrames
            // 
            this.numericUpDownFrames.Location = new System.Drawing.Point(102, 124);
            this.numericUpDownFrames.Maximum = new decimal(new int[] {
            65535,
            0,
            0,
            0});
            this.numericUpDownFrames.Name = "numericUpDownFrames";
            this.numericUpDownFrames.Size = new System.Drawing.Size(65, 21);
            this.numericUpDownFrames.TabIndex = 2;
            this.numericUpDownFrames.ValueChanged += new System.EventHandler(this.numericUpDownFrames_ValueChanged);
            // 
            // comboBoxEdgeMode
            // 
            this.comboBoxEdgeMode.FormattingEnabled = true;
            this.comboBoxEdgeMode.Location = new System.Drawing.Point(102, 89);
            this.comboBoxEdgeMode.Name = "comboBoxEdgeMode";
            this.comboBoxEdgeMode.Size = new System.Drawing.Size(67, 20);
            this.comboBoxEdgeMode.TabIndex = 1;
            this.comboBoxEdgeMode.SelectedIndexChanged += new System.EventHandler(this.comboBoxEdgeMode_SelectedIndexChanged);
            // 
            // comboBoxExpMode
            // 
            this.comboBoxExpMode.FormattingEnabled = true;
            this.comboBoxExpMode.Location = new System.Drawing.Point(102, 56);
            this.comboBoxExpMode.Name = "comboBoxExpMode";
            this.comboBoxExpMode.Size = new System.Drawing.Size(67, 20);
            this.comboBoxExpMode.TabIndex = 1;
            this.comboBoxExpMode.SelectedIndexChanged += new System.EventHandler(this.comboBoxExpMode_SelectedIndexChanged);
            // 
            // comboBoxTriggerMode
            // 
            this.comboBoxTriggerMode.FormattingEnabled = true;
            this.comboBoxTriggerMode.Location = new System.Drawing.Point(102, 23);
            this.comboBoxTriggerMode.Name = "comboBoxTriggerMode";
            this.comboBoxTriggerMode.Size = new System.Drawing.Size(99, 20);
            this.comboBoxTriggerMode.TabIndex = 1;
            this.comboBoxTriggerMode.SelectedIndexChanged += new System.EventHandler(this.comboBoxTriggerMode_SelectedIndexChanged);
            // 
            // label6
            // 
            this.label6.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.label6.Location = new System.Drawing.Point(170, 156);
            this.label6.Name = "label6";
            this.label6.Size = new System.Drawing.Size(89, 27);
            this.label6.TabIndex = 0;
            this.label6.Text = "us";
            this.label6.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // labelFilter
            // 
            this.labelFilter.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelFilter.Location = new System.Drawing.Point(8, 156);
            this.labelFilter.Name = "labelFilter";
            this.labelFilter.Size = new System.Drawing.Size(89, 27);
            this.labelFilter.TabIndex = 0;
            this.labelFilter.Text = "Signal Filter";
            this.labelFilter.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelFrames
            // 
            this.labelFrames.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelFrames.Location = new System.Drawing.Point(8, 119);
            this.labelFrames.Name = "labelFrames";
            this.labelFrames.Size = new System.Drawing.Size(89, 27);
            this.labelFrames.TabIndex = 0;
            this.labelFrames.Text = "Frames Per Signal";
            this.labelFrames.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelDUs
            // 
            this.labelDUs.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelDUs.Location = new System.Drawing.Point(173, 192);
            this.labelDUs.Name = "labelDUs";
            this.labelDUs.Size = new System.Drawing.Size(34, 18);
            this.labelDUs.TabIndex = 0;
            this.labelDUs.Text = "us";
            this.labelDUs.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelDMs
            // 
            this.labelDMs.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelDMs.Location = new System.Drawing.Point(112, 192);
            this.labelDMs.Name = "labelDMs";
            this.labelDMs.Size = new System.Drawing.Size(34, 18);
            this.labelDMs.TabIndex = 0;
            this.labelDMs.Text = "Ms";
            this.labelDMs.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelDelay
            // 
            this.labelDelay.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelDelay.Location = new System.Drawing.Point(13, 208);
            this.labelDelay.Name = "labelDelay";
            this.labelDelay.Size = new System.Drawing.Size(34, 23);
            this.labelDelay.TabIndex = 0;
            this.labelDelay.Text = "Delay";
            this.labelDelay.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelDSec
            // 
            this.labelDSec.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelDSec.Location = new System.Drawing.Point(57, 192);
            this.labelDSec.Name = "labelDSec";
            this.labelDSec.Size = new System.Drawing.Size(34, 18);
            this.labelDSec.TabIndex = 0;
            this.labelDSec.Text = "Sec";
            this.labelDSec.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelEdgeMode
            // 
            this.labelEdgeMode.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelEdgeMode.Location = new System.Drawing.Point(19, 87);
            this.labelEdgeMode.Name = "labelEdgeMode";
            this.labelEdgeMode.Size = new System.Drawing.Size(77, 23);
            this.labelEdgeMode.TabIndex = 0;
            this.labelEdgeMode.Text = "Edge Mode";
            this.labelEdgeMode.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelExpMode
            // 
            this.labelExpMode.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelExpMode.Location = new System.Drawing.Point(6, 54);
            this.labelExpMode.Name = "labelExpMode";
            this.labelExpMode.Size = new System.Drawing.Size(90, 23);
            this.labelExpMode.TabIndex = 0;
            this.labelExpMode.Text = "Exposure Mode";
            this.labelExpMode.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelTriggerMode
            // 
            this.labelTriggerMode.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelTriggerMode.Location = new System.Drawing.Point(19, 21);
            this.labelTriggerMode.Name = "labelTriggerMode";
            this.labelTriggerMode.Size = new System.Drawing.Size(77, 23);
            this.labelTriggerMode.TabIndex = 0;
            this.labelTriggerMode.Text = "Trigger Mode";
            this.labelTriggerMode.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // buttonLive
            // 
            this.buttonLive.Location = new System.Drawing.Point(10, 11);
            this.buttonLive.Name = "buttonLive";
            this.buttonLive.Size = new System.Drawing.Size(75, 23);
            this.buttonLive.TabIndex = 1;
            this.buttonLive.Text = "Live";
            this.buttonLive.UseVisualStyleBackColor = true;
            this.buttonLive.Click += new System.EventHandler(this.buttonLive_Click);
            // 
            // PannelTrigger
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.buttonLive);
            this.Controls.Add(this.groupBox1);
            this.Name = "PannelTrigger";
            this.Size = new System.Drawing.Size(298, 307);
            this.groupBox1.ResumeLayout(false);
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownUs)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownMs)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownSec)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownFilter)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownFrames)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.Button buttonDelayOK;
        private System.Windows.Forms.Button buttonSnap;
        private System.Windows.Forms.Button buttonStop;
        private System.Windows.Forms.NumericUpDown numericUpDownUs;
        private System.Windows.Forms.NumericUpDown numericUpDownMs;
        private System.Windows.Forms.NumericUpDown numericUpDownSec;
        private System.Windows.Forms.NumericUpDown numericUpDownFilter;
        private System.Windows.Forms.NumericUpDown numericUpDownFrames;
        private System.Windows.Forms.ComboBox comboBoxEdgeMode;
        private System.Windows.Forms.ComboBox comboBoxExpMode;
        private System.Windows.Forms.ComboBox comboBoxTriggerMode;
        private System.Windows.Forms.Label label6;
        private System.Windows.Forms.Label labelFilter;
        private System.Windows.Forms.Label labelFrames;
        private System.Windows.Forms.Label labelDUs;
        private System.Windows.Forms.Label labelDMs;
        private System.Windows.Forms.Label labelDelay;
        private System.Windows.Forms.Label labelDSec;
        private System.Windows.Forms.Label labelEdgeMode;
        private System.Windows.Forms.Label labelExpMode;
        private System.Windows.Forms.Label labelTriggerMode;
        private System.Windows.Forms.Button buttonLive;
    }
}
