
namespace SingleCamera
{
    partial class PanelControl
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
            this.trackBarGain = new System.Windows.Forms.TrackBar();
            this.textBoxAE = new System.Windows.Forms.TextBox();
            this.labelUs = new System.Windows.Forms.Label();
            this.labelMs = new System.Windows.Forms.Label();
            this.LabelSec = new System.Windows.Forms.Label();
            this.buttonOK = new System.Windows.Forms.Button();
            this.numericUpDownus = new System.Windows.Forms.NumericUpDown();
            this.numericUpDownMs = new System.Windows.Forms.NumericUpDown();
            this.numericUpDownSec = new System.Windows.Forms.NumericUpDown();
            this.comboBoxAE = new System.Windows.Forms.ComboBox();
            this.labelGain = new System.Windows.Forms.Label();
            this.comboBoxResolution = new System.Windows.Forms.ComboBox();
            this.label1 = new System.Windows.Forms.Label();
            this.labelResolution = new System.Windows.Forms.Label();
            this.buttonLive = new System.Windows.Forms.Button();
            this.groupBox2 = new System.Windows.Forms.GroupBox();
            this.buttonChoosePath = new System.Windows.Forms.Button();
            this.numericUpDownFrames = new System.Windows.Forms.NumericUpDown();
            this.textBoxName = new System.Windows.Forms.TextBox();
            this.textBoxPath = new System.Windows.Forms.TextBox();
            this.labelFrames = new System.Windows.Forms.Label();
            this.labelName = new System.Windows.Forms.Label();
            this.label3 = new System.Windows.Forms.Label();
            this.labelPath = new System.Windows.Forms.Label();
            this.buttonSave = new System.Windows.Forms.Button();
            this.groupBox1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarGain)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownus)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownMs)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownSec)).BeginInit();
            this.groupBox2.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownFrames)).BeginInit();
            this.SuspendLayout();
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.trackBarGain);
            this.groupBox1.Controls.Add(this.textBoxAE);
            this.groupBox1.Controls.Add(this.labelUs);
            this.groupBox1.Controls.Add(this.labelMs);
            this.groupBox1.Controls.Add(this.LabelSec);
            this.groupBox1.Controls.Add(this.buttonOK);
            this.groupBox1.Controls.Add(this.numericUpDownus);
            this.groupBox1.Controls.Add(this.numericUpDownMs);
            this.groupBox1.Controls.Add(this.numericUpDownSec);
            this.groupBox1.Controls.Add(this.comboBoxAE);
            this.groupBox1.Controls.Add(this.labelGain);
            this.groupBox1.Controls.Add(this.comboBoxResolution);
            this.groupBox1.Controls.Add(this.label1);
            this.groupBox1.Controls.Add(this.labelResolution);
            this.groupBox1.Controls.Add(this.buttonLive);
            this.groupBox1.Location = new System.Drawing.Point(10, 11);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(280, 232);
            this.groupBox1.TabIndex = 0;
            this.groupBox1.TabStop = false;
            // 
            // trackBarGain
            // 
            this.trackBarGain.Anchor = System.Windows.Forms.AnchorStyles.None;
            this.trackBarGain.Location = new System.Drawing.Point(104, 126);
            this.trackBarGain.Name = "trackBarGain";
            this.trackBarGain.Size = new System.Drawing.Size(130, 45);
            this.trackBarGain.TabIndex = 9;
            this.trackBarGain.TickStyle = System.Windows.Forms.TickStyle.None;
            this.trackBarGain.Scroll += new System.EventHandler(this.trackBarGain_Scroll);
            // 
            // textBoxAE
            // 
            this.textBoxAE.Location = new System.Drawing.Point(239, 127);
            this.textBoxAE.Name = "textBoxAE";
            this.textBoxAE.Size = new System.Drawing.Size(32, 21);
            this.textBoxAE.TabIndex = 8;
            this.textBoxAE.Text = "2";
            // 
            // labelUs
            // 
            this.labelUs.AutoSize = true;
            this.labelUs.Location = new System.Drawing.Point(173, 179);
            this.labelUs.Name = "labelUs";
            this.labelUs.Size = new System.Drawing.Size(17, 12);
            this.labelUs.TabIndex = 7;
            this.labelUs.Text = "us";
            this.labelUs.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // labelMs
            // 
            this.labelMs.AutoSize = true;
            this.labelMs.Location = new System.Drawing.Point(102, 179);
            this.labelMs.Name = "labelMs";
            this.labelMs.Size = new System.Drawing.Size(17, 12);
            this.labelMs.TabIndex = 7;
            this.labelMs.Text = "Ms";
            this.labelMs.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // LabelSec
            // 
            this.LabelSec.AutoSize = true;
            this.LabelSec.Location = new System.Drawing.Point(36, 179);
            this.LabelSec.Name = "LabelSec";
            this.LabelSec.Size = new System.Drawing.Size(23, 12);
            this.LabelSec.TabIndex = 7;
            this.LabelSec.Text = "Sec";
            this.LabelSec.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // buttonOK
            // 
            this.buttonOK.Location = new System.Drawing.Point(228, 196);
            this.buttonOK.Name = "buttonOK";
            this.buttonOK.Size = new System.Drawing.Size(46, 23);
            this.buttonOK.TabIndex = 6;
            this.buttonOK.Text = "OK";
            this.buttonOK.UseVisualStyleBackColor = true;
            this.buttonOK.Click += new System.EventHandler(this.buttonOK_Click);
            // 
            // numericUpDownus
            // 
            this.numericUpDownus.Location = new System.Drawing.Point(157, 197);
            this.numericUpDownus.Maximum = new decimal(new int[] {
            999,
            0,
            0,
            0});
            this.numericUpDownus.Name = "numericUpDownus";
            this.numericUpDownus.Size = new System.Drawing.Size(63, 21);
            this.numericUpDownus.TabIndex = 5;
            this.numericUpDownus.ValueChanged += new System.EventHandler(this.numericUpDownus_ValueChanged);
            // 
            // numericUpDownMs
            // 
            this.numericUpDownMs.Location = new System.Drawing.Point(88, 197);
            this.numericUpDownMs.Maximum = new decimal(new int[] {
            999,
            0,
            0,
            0});
            this.numericUpDownMs.Name = "numericUpDownMs";
            this.numericUpDownMs.Size = new System.Drawing.Size(63, 21);
            this.numericUpDownMs.TabIndex = 5;
            this.numericUpDownMs.ValueChanged += new System.EventHandler(this.numericUpDownMs_ValueChanged);
            // 
            // numericUpDownSec
            // 
            this.numericUpDownSec.Location = new System.Drawing.Point(19, 197);
            this.numericUpDownSec.Maximum = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDownSec.Name = "numericUpDownSec";
            this.numericUpDownSec.Size = new System.Drawing.Size(63, 21);
            this.numericUpDownSec.TabIndex = 5;
            this.numericUpDownSec.ValueChanged += new System.EventHandler(this.numericUpDownSec_ValueChanged);
            // 
            // comboBoxAE
            // 
            this.comboBoxAE.FormattingEnabled = true;
            this.comboBoxAE.Location = new System.Drawing.Point(113, 95);
            this.comboBoxAE.Name = "comboBoxAE";
            this.comboBoxAE.Size = new System.Drawing.Size(121, 20);
            this.comboBoxAE.TabIndex = 2;
            this.comboBoxAE.SelectedIndexChanged += new System.EventHandler(this.comboBoxAE_SelectedIndexChanged);
            // 
            // labelGain
            // 
            this.labelGain.Location = new System.Drawing.Point(6, 126);
            this.labelGain.Name = "labelGain";
            this.labelGain.Size = new System.Drawing.Size(76, 23);
            this.labelGain.TabIndex = 1;
            this.labelGain.Text = "Gain";
            this.labelGain.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // comboBoxResolution
            // 
            this.comboBoxResolution.FormattingEnabled = true;
            this.comboBoxResolution.Location = new System.Drawing.Point(113, 59);
            this.comboBoxResolution.Name = "comboBoxResolution";
            this.comboBoxResolution.Size = new System.Drawing.Size(121, 20);
            this.comboBoxResolution.TabIndex = 2;
            this.comboBoxResolution.SelectedIndexChanged += new System.EventHandler(this.comboBoxResolution_SelectedIndexChanged);
            // 
            // label1
            // 
            this.label1.Location = new System.Drawing.Point(6, 95);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(76, 23);
            this.label1.TabIndex = 1;
            this.label1.Text = "AE Mode";
            this.label1.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelResolution
            // 
            this.labelResolution.Location = new System.Drawing.Point(6, 57);
            this.labelResolution.Name = "labelResolution";
            this.labelResolution.Size = new System.Drawing.Size(76, 23);
            this.labelResolution.TabIndex = 1;
            this.labelResolution.Text = "Resolution";
            this.labelResolution.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // buttonLive
            // 
            this.buttonLive.Location = new System.Drawing.Point(7, 21);
            this.buttonLive.Name = "buttonLive";
            this.buttonLive.Size = new System.Drawing.Size(75, 23);
            this.buttonLive.TabIndex = 0;
            this.buttonLive.Text = "Live";
            this.buttonLive.UseVisualStyleBackColor = true;
            this.buttonLive.Click += new System.EventHandler(this.buttonLive_Click);
            // 
            // groupBox2
            // 
            this.groupBox2.Controls.Add(this.buttonChoosePath);
            this.groupBox2.Controls.Add(this.numericUpDownFrames);
            this.groupBox2.Controls.Add(this.textBoxName);
            this.groupBox2.Controls.Add(this.textBoxPath);
            this.groupBox2.Controls.Add(this.labelFrames);
            this.groupBox2.Controls.Add(this.labelName);
            this.groupBox2.Controls.Add(this.label3);
            this.groupBox2.Controls.Add(this.labelPath);
            this.groupBox2.Controls.Add(this.buttonSave);
            this.groupBox2.Location = new System.Drawing.Point(10, 261);
            this.groupBox2.Name = "groupBox2";
            this.groupBox2.Size = new System.Drawing.Size(280, 173);
            this.groupBox2.TabIndex = 1;
            this.groupBox2.TabStop = false;
            // 
            // buttonChoosePath
            // 
            this.buttonChoosePath.Location = new System.Drawing.Point(223, 61);
            this.buttonChoosePath.Name = "buttonChoosePath";
            this.buttonChoosePath.Size = new System.Drawing.Size(48, 23);
            this.buttonChoosePath.TabIndex = 4;
            this.buttonChoosePath.Text = "...";
            this.buttonChoosePath.UseVisualStyleBackColor = true;
            this.buttonChoosePath.Click += new System.EventHandler(this.buttonChoosePath_Click);
            // 
            // numericUpDownFrames
            // 
            this.numericUpDownFrames.Location = new System.Drawing.Point(78, 137);
            this.numericUpDownFrames.Name = "numericUpDownFrames";
            this.numericUpDownFrames.Size = new System.Drawing.Size(73, 21);
            this.numericUpDownFrames.TabIndex = 3;
            this.numericUpDownFrames.Value = new decimal(new int[] {
            1,
            0,
            0,
            0});
            this.numericUpDownFrames.ValueChanged += new System.EventHandler(this.numericUpDownFrames_ValueChanged);
            // 
            // textBoxName
            // 
            this.textBoxName.Location = new System.Drawing.Point(76, 98);
            this.textBoxName.Name = "textBoxName";
            this.textBoxName.Size = new System.Drawing.Size(75, 21);
            this.textBoxName.TabIndex = 2;
            this.textBoxName.Text = "TU";
            this.textBoxName.TextChanged += new System.EventHandler(this.textBoxName_TextChanged);
            // 
            // textBoxPath
            // 
            this.textBoxPath.Location = new System.Drawing.Point(76, 62);
            this.textBoxPath.Name = "textBoxPath";
            this.textBoxPath.Size = new System.Drawing.Size(132, 21);
            this.textBoxPath.TabIndex = 2;
            this.textBoxPath.TextChanged += new System.EventHandler(this.textBoxPath_TextChanged);
            // 
            // labelFrames
            // 
            this.labelFrames.ImageAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.labelFrames.Location = new System.Drawing.Point(6, 136);
            this.labelFrames.Name = "labelFrames";
            this.labelFrames.Size = new System.Drawing.Size(65, 23);
            this.labelFrames.TabIndex = 1;
            this.labelFrames.Text = "Frames";
            this.labelFrames.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelName
            // 
            this.labelName.ImageAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.labelName.Location = new System.Drawing.Point(6, 96);
            this.labelName.Name = "labelName";
            this.labelName.Size = new System.Drawing.Size(65, 23);
            this.labelName.TabIndex = 1;
            this.labelName.Text = "Name";
            this.labelName.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // label3
            // 
            this.label3.ImageAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.label3.Location = new System.Drawing.Point(6, 96);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(65, 23);
            this.label3.TabIndex = 1;
            this.label3.Text = "Path";
            this.label3.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelPath
            // 
            this.labelPath.ImageAlign = System.Drawing.ContentAlignment.MiddleRight;
            this.labelPath.Location = new System.Drawing.Point(6, 61);
            this.labelPath.Name = "labelPath";
            this.labelPath.Size = new System.Drawing.Size(65, 23);
            this.labelPath.TabIndex = 1;
            this.labelPath.Text = "Path";
            this.labelPath.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // buttonSave
            // 
            this.buttonSave.Location = new System.Drawing.Point(8, 21);
            this.buttonSave.Name = "buttonSave";
            this.buttonSave.Size = new System.Drawing.Size(75, 23);
            this.buttonSave.TabIndex = 0;
            this.buttonSave.Text = "Save";
            this.buttonSave.UseVisualStyleBackColor = true;
            this.buttonSave.Click += new System.EventHandler(this.buttonSave_Click);
            // 
            // PanelControl
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.groupBox2);
            this.Controls.Add(this.groupBox1);
            this.Name = "PanelControl";
            this.Size = new System.Drawing.Size(300, 444);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarGain)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownus)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownMs)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownSec)).EndInit();
            this.groupBox2.ResumeLayout(false);
            this.groupBox2.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownFrames)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.ComboBox comboBoxAE;
        private System.Windows.Forms.Label labelGain;
        private System.Windows.Forms.ComboBox comboBoxResolution;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Label labelResolution;
        private System.Windows.Forms.Button buttonLive;
        private System.Windows.Forms.Label LabelSec;
        private System.Windows.Forms.Button buttonOK;
        private System.Windows.Forms.NumericUpDown numericUpDownus;
        private System.Windows.Forms.NumericUpDown numericUpDownMs;
        private System.Windows.Forms.NumericUpDown numericUpDownSec;
        private System.Windows.Forms.TextBox textBoxAE;
        private System.Windows.Forms.Label labelUs;
        private System.Windows.Forms.Label labelMs;
        private System.Windows.Forms.TrackBar trackBarGain;
        private System.Windows.Forms.GroupBox groupBox2;
        private System.Windows.Forms.Label labelPath;
        private System.Windows.Forms.Button buttonSave;
        private System.Windows.Forms.Button buttonChoosePath;
        private System.Windows.Forms.NumericUpDown numericUpDownFrames;
        private System.Windows.Forms.TextBox textBoxName;
        private System.Windows.Forms.TextBox textBoxPath;
        private System.Windows.Forms.Label labelFrames;
        private System.Windows.Forms.Label labelName;
        private System.Windows.Forms.Label label3;
    }
}
