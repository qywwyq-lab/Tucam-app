
namespace ImageProcessingAdjustment
{
    partial class PanelImage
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
            this.buttonLive = new System.Windows.Forms.Button();
            this.groupBox1 = new System.Windows.Forms.GroupBox();
            this.checkBoxLevelRight = new System.Windows.Forms.CheckBox();
            this.checkBoxLevelLeft = new System.Windows.Forms.CheckBox();
            this.textBoxDPC = new System.Windows.Forms.TextBox();
            this.textBoxPermeability = new System.Windows.Forms.TextBox();
            this.textBoxOffset = new System.Windows.Forms.TextBox();
            this.textBoxSharpen = new System.Windows.Forms.TextBox();
            this.textBoxConstrast = new System.Windows.Forms.TextBox();
            this.textBoxGamma = new System.Windows.Forms.TextBox();
            this.textBoxRight = new System.Windows.Forms.TextBox();
            this.textBoxLeft = new System.Windows.Forms.TextBox();
            this.trackBarDPC = new System.Windows.Forms.TrackBar();
            this.trackBarPermeability = new System.Windows.Forms.TrackBar();
            this.trackBarOffset = new System.Windows.Forms.TrackBar();
            this.trackBarSharpen = new System.Windows.Forms.TrackBar();
            this.trackBarConstrast = new System.Windows.Forms.TrackBar();
            this.trackBarGamma = new System.Windows.Forms.TrackBar();
            this.trackBarLevelR = new System.Windows.Forms.TrackBar();
            this.trackBarLevelL = new System.Windows.Forms.TrackBar();
            this.numericUpDownIgnore = new System.Windows.Forms.NumericUpDown();
            this.labelPercent = new System.Windows.Forms.Label();
            this.labelDPC = new System.Windows.Forms.Label();
            this.labelPer = new System.Windows.Forms.Label();
            this.labelOffset = new System.Windows.Forms.Label();
            this.labelSharpen = new System.Windows.Forms.Label();
            this.labelContrast = new System.Windows.Forms.Label();
            this.labelGamma = new System.Windows.Forms.Label();
            this.labelRight = new System.Windows.Forms.Label();
            this.labelLeft = new System.Windows.Forms.Label();
            this.labelIgnore = new System.Windows.Forms.Label();
            this.buttonDefault = new System.Windows.Forms.Button();
            this.groupBox1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarDPC)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarPermeability)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarOffset)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarSharpen)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarConstrast)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarGamma)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarLevelR)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarLevelL)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownIgnore)).BeginInit();
            this.SuspendLayout();
            // 
            // buttonLive
            // 
            this.buttonLive.Location = new System.Drawing.Point(13, 13);
            this.buttonLive.Name = "buttonLive";
            this.buttonLive.Size = new System.Drawing.Size(75, 23);
            this.buttonLive.TabIndex = 0;
            this.buttonLive.Text = "Live";
            this.buttonLive.UseVisualStyleBackColor = true;
            this.buttonLive.Click += new System.EventHandler(this.buttonLive_Click);
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.checkBoxLevelRight);
            this.groupBox1.Controls.Add(this.checkBoxLevelLeft);
            this.groupBox1.Controls.Add(this.textBoxDPC);
            this.groupBox1.Controls.Add(this.textBoxPermeability);
            this.groupBox1.Controls.Add(this.textBoxOffset);
            this.groupBox1.Controls.Add(this.textBoxSharpen);
            this.groupBox1.Controls.Add(this.textBoxConstrast);
            this.groupBox1.Controls.Add(this.textBoxGamma);
            this.groupBox1.Controls.Add(this.textBoxRight);
            this.groupBox1.Controls.Add(this.textBoxLeft);
            this.groupBox1.Controls.Add(this.trackBarDPC);
            this.groupBox1.Controls.Add(this.trackBarPermeability);
            this.groupBox1.Controls.Add(this.trackBarOffset);
            this.groupBox1.Controls.Add(this.trackBarSharpen);
            this.groupBox1.Controls.Add(this.trackBarConstrast);
            this.groupBox1.Controls.Add(this.trackBarGamma);
            this.groupBox1.Controls.Add(this.trackBarLevelR);
            this.groupBox1.Controls.Add(this.trackBarLevelL);
            this.groupBox1.Controls.Add(this.numericUpDownIgnore);
            this.groupBox1.Controls.Add(this.labelPercent);
            this.groupBox1.Controls.Add(this.labelDPC);
            this.groupBox1.Controls.Add(this.labelPer);
            this.groupBox1.Controls.Add(this.labelOffset);
            this.groupBox1.Controls.Add(this.labelSharpen);
            this.groupBox1.Controls.Add(this.labelContrast);
            this.groupBox1.Controls.Add(this.labelGamma);
            this.groupBox1.Controls.Add(this.labelRight);
            this.groupBox1.Controls.Add(this.labelLeft);
            this.groupBox1.Controls.Add(this.labelIgnore);
            this.groupBox1.Controls.Add(this.buttonDefault);
            this.groupBox1.Location = new System.Drawing.Point(13, 42);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(283, 365);
            this.groupBox1.TabIndex = 1;
            this.groupBox1.TabStop = false;
            // 
            // checkBoxLevelRight
            // 
            this.checkBoxLevelRight.AutoSize = true;
            this.checkBoxLevelRight.Location = new System.Drawing.Point(262, 121);
            this.checkBoxLevelRight.Name = "checkBoxLevelRight";
            this.checkBoxLevelRight.Size = new System.Drawing.Size(15, 14);
            this.checkBoxLevelRight.TabIndex = 6;
            this.checkBoxLevelRight.UseVisualStyleBackColor = true;
            this.checkBoxLevelRight.CheckedChanged += new System.EventHandler(this.checkBoxLevelRight_CheckedChanged);
            // 
            // checkBoxLevelLeft
            // 
            this.checkBoxLevelLeft.AutoSize = true;
            this.checkBoxLevelLeft.Location = new System.Drawing.Point(262, 88);
            this.checkBoxLevelLeft.Name = "checkBoxLevelLeft";
            this.checkBoxLevelLeft.Size = new System.Drawing.Size(15, 14);
            this.checkBoxLevelLeft.TabIndex = 6;
            this.checkBoxLevelLeft.UseVisualStyleBackColor = true;
            this.checkBoxLevelLeft.CheckedChanged += new System.EventHandler(this.checkBoxLevelLeft_CheckedChanged);
            // 
            // textBoxDPC
            // 
            this.textBoxDPC.Location = new System.Drawing.Point(209, 322);
            this.textBoxDPC.Name = "textBoxDPC";
            this.textBoxDPC.Size = new System.Drawing.Size(48, 21);
            this.textBoxDPC.TabIndex = 5;
            this.textBoxDPC.Text = "0";
            // 
            // textBoxPermeability
            // 
            this.textBoxPermeability.Location = new System.Drawing.Point(209, 289);
            this.textBoxPermeability.Name = "textBoxPermeability";
            this.textBoxPermeability.Size = new System.Drawing.Size(48, 21);
            this.textBoxPermeability.TabIndex = 5;
            this.textBoxPermeability.Text = "16";
            // 
            // textBoxOffset
            // 
            this.textBoxOffset.Location = new System.Drawing.Point(209, 256);
            this.textBoxOffset.Name = "textBoxOffset";
            this.textBoxOffset.Size = new System.Drawing.Size(48, 21);
            this.textBoxOffset.TabIndex = 5;
            this.textBoxOffset.Text = "0";
            // 
            // textBoxSharpen
            // 
            this.textBoxSharpen.Location = new System.Drawing.Point(209, 222);
            this.textBoxSharpen.Name = "textBoxSharpen";
            this.textBoxSharpen.Size = new System.Drawing.Size(48, 21);
            this.textBoxSharpen.TabIndex = 5;
            this.textBoxSharpen.Text = "25";
            // 
            // textBoxConstrast
            // 
            this.textBoxConstrast.Location = new System.Drawing.Point(209, 187);
            this.textBoxConstrast.Name = "textBoxConstrast";
            this.textBoxConstrast.Size = new System.Drawing.Size(48, 21);
            this.textBoxConstrast.TabIndex = 5;
            this.textBoxConstrast.Text = "33";
            // 
            // textBoxGamma
            // 
            this.textBoxGamma.Location = new System.Drawing.Point(209, 153);
            this.textBoxGamma.Name = "textBoxGamma";
            this.textBoxGamma.Size = new System.Drawing.Size(48, 21);
            this.textBoxGamma.TabIndex = 5;
            this.textBoxGamma.Text = "2.10";
            // 
            // textBoxRight
            // 
            this.textBoxRight.Location = new System.Drawing.Point(209, 118);
            this.textBoxRight.Name = "textBoxRight";
            this.textBoxRight.Size = new System.Drawing.Size(48, 21);
            this.textBoxRight.TabIndex = 5;
            this.textBoxRight.Text = "255";
            // 
            // textBoxLeft
            // 
            this.textBoxLeft.Location = new System.Drawing.Point(209, 85);
            this.textBoxLeft.Name = "textBoxLeft";
            this.textBoxLeft.Size = new System.Drawing.Size(48, 21);
            this.textBoxLeft.TabIndex = 5;
            this.textBoxLeft.Text = "0";
            // 
            // trackBarDPC
            // 
            this.trackBarDPC.CausesValidation = false;
            this.trackBarDPC.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarDPC.Location = new System.Drawing.Point(88, 321);
            this.trackBarDPC.Name = "trackBarDPC";
            this.trackBarDPC.Size = new System.Drawing.Size(120, 45);
            this.trackBarDPC.TabIndex = 4;
            this.trackBarDPC.TickStyle = System.Windows.Forms.TickStyle.None;
            this.trackBarDPC.Scroll += new System.EventHandler(this.trackBarDPC_Scroll);
            // 
            // trackBarPermeability
            // 
            this.trackBarPermeability.CausesValidation = false;
            this.trackBarPermeability.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarPermeability.Location = new System.Drawing.Point(88, 288);
            this.trackBarPermeability.Name = "trackBarPermeability";
            this.trackBarPermeability.Size = new System.Drawing.Size(120, 45);
            this.trackBarPermeability.TabIndex = 4;
            this.trackBarPermeability.TickStyle = System.Windows.Forms.TickStyle.None;
            this.trackBarPermeability.Scroll += new System.EventHandler(this.trackBarPermeability_Scroll);
            // 
            // trackBarOffset
            // 
            this.trackBarOffset.CausesValidation = false;
            this.trackBarOffset.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarOffset.Location = new System.Drawing.Point(88, 255);
            this.trackBarOffset.Name = "trackBarOffset";
            this.trackBarOffset.Size = new System.Drawing.Size(120, 45);
            this.trackBarOffset.TabIndex = 4;
            this.trackBarOffset.TickStyle = System.Windows.Forms.TickStyle.None;
            this.trackBarOffset.Scroll += new System.EventHandler(this.trackBarOffset_Scroll);
            // 
            // trackBarSharpen
            // 
            this.trackBarSharpen.CausesValidation = false;
            this.trackBarSharpen.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarSharpen.Location = new System.Drawing.Point(88, 221);
            this.trackBarSharpen.Name = "trackBarSharpen";
            this.trackBarSharpen.Size = new System.Drawing.Size(120, 45);
            this.trackBarSharpen.TabIndex = 4;
            this.trackBarSharpen.TickStyle = System.Windows.Forms.TickStyle.None;
            this.trackBarSharpen.Scroll += new System.EventHandler(this.trackBarSharpen_Scroll);
            // 
            // trackBarConstrast
            // 
            this.trackBarConstrast.CausesValidation = false;
            this.trackBarConstrast.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarConstrast.Location = new System.Drawing.Point(88, 186);
            this.trackBarConstrast.Name = "trackBarConstrast";
            this.trackBarConstrast.Size = new System.Drawing.Size(120, 45);
            this.trackBarConstrast.TabIndex = 4;
            this.trackBarConstrast.TickStyle = System.Windows.Forms.TickStyle.None;
            this.trackBarConstrast.Scroll += new System.EventHandler(this.trackBarConstrast_Scroll);
            // 
            // trackBarGamma
            // 
            this.trackBarGamma.CausesValidation = false;
            this.trackBarGamma.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarGamma.Location = new System.Drawing.Point(88, 152);
            this.trackBarGamma.Name = "trackBarGamma";
            this.trackBarGamma.Size = new System.Drawing.Size(120, 45);
            this.trackBarGamma.TabIndex = 4;
            this.trackBarGamma.TickStyle = System.Windows.Forms.TickStyle.None;
            this.trackBarGamma.Scroll += new System.EventHandler(this.trackBarGamma_Scroll);
            // 
            // trackBarLevelR
            // 
            this.trackBarLevelR.CausesValidation = false;
            this.trackBarLevelR.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarLevelR.Location = new System.Drawing.Point(88, 117);
            this.trackBarLevelR.Name = "trackBarLevelR";
            this.trackBarLevelR.Size = new System.Drawing.Size(120, 45);
            this.trackBarLevelR.TabIndex = 4;
            this.trackBarLevelR.TickStyle = System.Windows.Forms.TickStyle.None;
            this.trackBarLevelR.Scroll += new System.EventHandler(this.trackBarLevelR_Scroll);
            // 
            // trackBarLevelL
            // 
            this.trackBarLevelL.CausesValidation = false;
            this.trackBarLevelL.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarLevelL.Location = new System.Drawing.Point(88, 84);
            this.trackBarLevelL.Name = "trackBarLevelL";
            this.trackBarLevelL.Size = new System.Drawing.Size(120, 45);
            this.trackBarLevelL.TabIndex = 4;
            this.trackBarLevelL.TickStyle = System.Windows.Forms.TickStyle.None;
            this.trackBarLevelL.Scroll += new System.EventHandler(this.trackBarLevelL_Scroll);
            // 
            // numericUpDownIgnore
            // 
            this.numericUpDownIgnore.DecimalPlaces = 2;
            this.numericUpDownIgnore.Location = new System.Drawing.Point(209, 51);
            this.numericUpDownIgnore.Name = "numericUpDownIgnore";
            this.numericUpDownIgnore.Size = new System.Drawing.Size(48, 21);
            this.numericUpDownIgnore.TabIndex = 2;
            this.numericUpDownIgnore.ValueChanged += new System.EventHandler(this.numericUpDownIgnore_ValueChanged);
            // 
            // labelPercent
            // 
            this.labelPercent.Location = new System.Drawing.Point(257, 51);
            this.labelPercent.Name = "labelPercent";
            this.labelPercent.Size = new System.Drawing.Size(22, 23);
            this.labelPercent.TabIndex = 1;
            this.labelPercent.Text = "%";
            this.labelPercent.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // labelDPC
            // 
            this.labelDPC.Location = new System.Drawing.Point(6, 321);
            this.labelDPC.Name = "labelDPC";
            this.labelDPC.Size = new System.Drawing.Size(76, 23);
            this.labelDPC.TabIndex = 1;
            this.labelDPC.Text = "DPC";
            this.labelDPC.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelPer
            // 
            this.labelPer.Location = new System.Drawing.Point(0, 288);
            this.labelPer.Name = "labelPer";
            this.labelPer.Size = new System.Drawing.Size(82, 23);
            this.labelPer.TabIndex = 1;
            this.labelPer.Text = "Permeability";
            this.labelPer.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelOffset
            // 
            this.labelOffset.Location = new System.Drawing.Point(6, 255);
            this.labelOffset.Name = "labelOffset";
            this.labelOffset.Size = new System.Drawing.Size(76, 23);
            this.labelOffset.TabIndex = 1;
            this.labelOffset.Text = "Offset";
            this.labelOffset.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelSharpen
            // 
            this.labelSharpen.Location = new System.Drawing.Point(6, 221);
            this.labelSharpen.Name = "labelSharpen";
            this.labelSharpen.Size = new System.Drawing.Size(76, 23);
            this.labelSharpen.TabIndex = 1;
            this.labelSharpen.Text = "Sharpen";
            this.labelSharpen.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelContrast
            // 
            this.labelContrast.Location = new System.Drawing.Point(6, 186);
            this.labelContrast.Name = "labelContrast";
            this.labelContrast.Size = new System.Drawing.Size(76, 23);
            this.labelContrast.TabIndex = 1;
            this.labelContrast.Text = "Constrast";
            this.labelContrast.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelGamma
            // 
            this.labelGamma.Location = new System.Drawing.Point(6, 152);
            this.labelGamma.Name = "labelGamma";
            this.labelGamma.Size = new System.Drawing.Size(76, 23);
            this.labelGamma.TabIndex = 1;
            this.labelGamma.Text = "Gamma";
            this.labelGamma.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelRight
            // 
            this.labelRight.Location = new System.Drawing.Point(6, 117);
            this.labelRight.Name = "labelRight";
            this.labelRight.Size = new System.Drawing.Size(76, 23);
            this.labelRight.TabIndex = 1;
            this.labelRight.Text = "LevelR";
            this.labelRight.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelLeft
            // 
            this.labelLeft.Location = new System.Drawing.Point(6, 84);
            this.labelLeft.Name = "labelLeft";
            this.labelLeft.Size = new System.Drawing.Size(76, 23);
            this.labelLeft.TabIndex = 1;
            this.labelLeft.Text = "LevelL";
            this.labelLeft.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelIgnore
            // 
            this.labelIgnore.Location = new System.Drawing.Point(86, 50);
            this.labelIgnore.Name = "labelIgnore";
            this.labelIgnore.Size = new System.Drawing.Size(117, 23);
            this.labelIgnore.TabIndex = 1;
            this.labelIgnore.Text = "Auto Level Ignore";
            this.labelIgnore.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // buttonDefault
            // 
            this.buttonDefault.Location = new System.Drawing.Point(167, 20);
            this.buttonDefault.Name = "buttonDefault";
            this.buttonDefault.Size = new System.Drawing.Size(83, 23);
            this.buttonDefault.TabIndex = 0;
            this.buttonDefault.Text = "Default All";
            this.buttonDefault.UseVisualStyleBackColor = true;
            this.buttonDefault.Click += new System.EventHandler(this.buttonDefault_Click);
            // 
            // PanelImage
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.groupBox1);
            this.Controls.Add(this.buttonLive);
            this.Name = "PanelImage";
            this.Size = new System.Drawing.Size(310, 426);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarDPC)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarPermeability)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarOffset)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarSharpen)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarConstrast)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarGamma)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarLevelR)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarLevelL)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownIgnore)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Button buttonLive;
        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.NumericUpDown numericUpDownIgnore;
        private System.Windows.Forms.Label labelPercent;
        private System.Windows.Forms.Label labelLeft;
        private System.Windows.Forms.Label labelIgnore;
        private System.Windows.Forms.Button buttonDefault;
        private System.Windows.Forms.CheckBox checkBoxLevelRight;
        private System.Windows.Forms.CheckBox checkBoxLevelLeft;
        private System.Windows.Forms.TextBox textBoxDPC;
        private System.Windows.Forms.TextBox textBoxPermeability;
        private System.Windows.Forms.TextBox textBoxOffset;
        private System.Windows.Forms.TextBox textBoxSharpen;
        private System.Windows.Forms.TextBox textBoxConstrast;
        private System.Windows.Forms.TextBox textBoxGamma;
        private System.Windows.Forms.TextBox textBoxRight;
        private System.Windows.Forms.TextBox textBoxLeft;
        private System.Windows.Forms.TrackBar trackBarDPC;
        private System.Windows.Forms.TrackBar trackBarPermeability;
        private System.Windows.Forms.TrackBar trackBarOffset;
        private System.Windows.Forms.TrackBar trackBarSharpen;
        private System.Windows.Forms.TrackBar trackBarConstrast;
        private System.Windows.Forms.TrackBar trackBarGamma;
        private System.Windows.Forms.TrackBar trackBarLevelR;
        private System.Windows.Forms.TrackBar trackBarLevelL;
        private System.Windows.Forms.Label labelDPC;
        private System.Windows.Forms.Label labelPer;
        private System.Windows.Forms.Label labelOffset;
        private System.Windows.Forms.Label labelSharpen;
        private System.Windows.Forms.Label labelContrast;
        private System.Windows.Forms.Label labelGamma;
        private System.Windows.Forms.Label labelRight;
    }
}
