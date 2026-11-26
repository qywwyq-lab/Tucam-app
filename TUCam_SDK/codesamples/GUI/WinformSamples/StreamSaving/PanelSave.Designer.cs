
namespace StreamSaving
{
    partial class PanelSave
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
            this.groupBox = new System.Windows.Forms.GroupBox();
            this.label3 = new System.Windows.Forms.Label();
            this.comboBoxFormat = new System.Windows.Forms.ComboBox();
            this.numericUpDownBuffers = new System.Windows.Forms.NumericUpDown();
            this.numericUpDownStacks = new System.Windows.Forms.NumericUpDown();
            this.numericUpDownFrames = new System.Windows.Forms.NumericUpDown();
            this.textBoxName = new System.Windows.Forms.TextBox();
            this.textBoxPath = new System.Windows.Forms.TextBox();
            this.label1 = new System.Windows.Forms.Label();
            this.label2 = new System.Windows.Forms.Label();
            this.labelStacks = new System.Windows.Forms.Label();
            this.labelFrames = new System.Windows.Forms.Label();
            this.labelName = new System.Windows.Forms.Label();
            this.labelPath = new System.Windows.Forms.Label();
            this.buttonPath = new System.Windows.Forms.Button();
            this.buttonSave = new System.Windows.Forms.Button();
            this.groupBox.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownBuffers)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownStacks)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownFrames)).BeginInit();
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
            // groupBox
            // 
            this.groupBox.Controls.Add(this.label3);
            this.groupBox.Controls.Add(this.comboBoxFormat);
            this.groupBox.Controls.Add(this.numericUpDownBuffers);
            this.groupBox.Controls.Add(this.numericUpDownStacks);
            this.groupBox.Controls.Add(this.numericUpDownFrames);
            this.groupBox.Controls.Add(this.textBoxName);
            this.groupBox.Controls.Add(this.textBoxPath);
            this.groupBox.Controls.Add(this.label1);
            this.groupBox.Controls.Add(this.label2);
            this.groupBox.Controls.Add(this.labelStacks);
            this.groupBox.Controls.Add(this.labelFrames);
            this.groupBox.Controls.Add(this.labelName);
            this.groupBox.Controls.Add(this.labelPath);
            this.groupBox.Controls.Add(this.buttonPath);
            this.groupBox.Controls.Add(this.buttonSave);
            this.groupBox.Location = new System.Drawing.Point(3, 43);
            this.groupBox.Name = "groupBox";
            this.groupBox.Size = new System.Drawing.Size(294, 230);
            this.groupBox.TabIndex = 1;
            this.groupBox.TabStop = false;
            // 
            // label3
            // 
            this.label3.Location = new System.Drawing.Point(6, 193);
            this.label3.Name = "label3";
            this.label3.Size = new System.Drawing.Size(52, 23);
            this.label3.TabIndex = 5;
            this.label3.Text = "Buffers";
            this.label3.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // comboBoxFormat
            // 
            this.comboBoxFormat.FormattingEnabled = true;
            this.comboBoxFormat.ItemHeight = 12;
            this.comboBoxFormat.Location = new System.Drawing.Point(113, 95);
            this.comboBoxFormat.Name = "comboBoxFormat";
            this.comboBoxFormat.Size = new System.Drawing.Size(68, 20);
            this.comboBoxFormat.TabIndex = 4;
            this.comboBoxFormat.SelectedIndexChanged += new System.EventHandler(this.comboBoxFormat_SelectedIndexChanged);
            // 
            // numericUpDownBuffers
            // 
            this.numericUpDownBuffers.Location = new System.Drawing.Point(64, 196);
            this.numericUpDownBuffers.Name = "numericUpDownBuffers";
            this.numericUpDownBuffers.Size = new System.Drawing.Size(42, 21);
            this.numericUpDownBuffers.TabIndex = 3;
            this.numericUpDownBuffers.ValueChanged += new System.EventHandler(this.numericUpDownBuffers_ValueChanged);
            // 
            // numericUpDownStacks
            // 
            this.numericUpDownStacks.Location = new System.Drawing.Point(65, 164);
            this.numericUpDownStacks.Name = "numericUpDownStacks";
            this.numericUpDownStacks.Size = new System.Drawing.Size(42, 21);
            this.numericUpDownStacks.TabIndex = 3;
            this.numericUpDownStacks.ValueChanged += new System.EventHandler(this.numericUpDownStacks_ValueChanged);
            // 
            // numericUpDownFrames
            // 
            this.numericUpDownFrames.Location = new System.Drawing.Point(64, 131);
            this.numericUpDownFrames.Name = "numericUpDownFrames";
            this.numericUpDownFrames.Size = new System.Drawing.Size(42, 21);
            this.numericUpDownFrames.TabIndex = 3;
            // 
            // textBoxName
            // 
            this.textBoxName.Location = new System.Drawing.Point(64, 95);
            this.textBoxName.Name = "textBoxName";
            this.textBoxName.Size = new System.Drawing.Size(42, 21);
            this.textBoxName.TabIndex = 2;
            // 
            // textBoxPath
            // 
            this.textBoxPath.Location = new System.Drawing.Point(64, 60);
            this.textBoxPath.Name = "textBoxPath";
            this.textBoxPath.Size = new System.Drawing.Size(165, 21);
            this.textBoxPath.TabIndex = 2;
            // 
            // label1
            // 
            this.label1.Location = new System.Drawing.Point(113, 163);
            this.label1.Name = "label1";
            this.label1.Size = new System.Drawing.Size(52, 23);
            this.label1.TabIndex = 1;
            this.label1.Text = "Max:4GB";
            this.label1.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // label2
            // 
            this.label2.Location = new System.Drawing.Point(113, 196);
            this.label2.Name = "label2";
            this.label2.Size = new System.Drawing.Size(166, 31);
            this.label2.TabIndex = 1;
            this.label2.Text = "Notics:Greater than the frame rate";
            // 
            // labelStacks
            // 
            this.labelStacks.Location = new System.Drawing.Point(6, 163);
            this.labelStacks.Name = "labelStacks";
            this.labelStacks.Size = new System.Drawing.Size(52, 23);
            this.labelStacks.TabIndex = 1;
            this.labelStacks.Text = "Stacks";
            this.labelStacks.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelFrames
            // 
            this.labelFrames.Location = new System.Drawing.Point(5, 130);
            this.labelFrames.Name = "labelFrames";
            this.labelFrames.Size = new System.Drawing.Size(52, 23);
            this.labelFrames.TabIndex = 1;
            this.labelFrames.Text = "Frames";
            this.labelFrames.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelName
            // 
            this.labelName.Location = new System.Drawing.Point(5, 95);
            this.labelName.Name = "labelName";
            this.labelName.Size = new System.Drawing.Size(52, 23);
            this.labelName.TabIndex = 1;
            this.labelName.Text = "Name";
            this.labelName.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelPath
            // 
            this.labelPath.Location = new System.Drawing.Point(5, 60);
            this.labelPath.Name = "labelPath";
            this.labelPath.Size = new System.Drawing.Size(52, 23);
            this.labelPath.TabIndex = 1;
            this.labelPath.Text = "Path";
            this.labelPath.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // buttonPath
            // 
            this.buttonPath.Location = new System.Drawing.Point(235, 58);
            this.buttonPath.Name = "buttonPath";
            this.buttonPath.Size = new System.Drawing.Size(44, 23);
            this.buttonPath.TabIndex = 0;
            this.buttonPath.Text = "...";
            this.buttonPath.UseVisualStyleBackColor = true;
            this.buttonPath.Click += new System.EventHandler(this.buttonPath_Click);
            // 
            // buttonSave
            // 
            this.buttonSave.Location = new System.Drawing.Point(16, 20);
            this.buttonSave.Name = "buttonSave";
            this.buttonSave.Size = new System.Drawing.Size(75, 23);
            this.buttonSave.TabIndex = 0;
            this.buttonSave.Text = "Save";
            this.buttonSave.UseVisualStyleBackColor = true;
            this.buttonSave.Click += new System.EventHandler(this.buttonSave_Click);
            // 
            // PanelSave
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.groupBox);
            this.Controls.Add(this.buttonLive);
            this.Name = "PanelSave";
            this.Size = new System.Drawing.Size(300, 284);
            this.groupBox.ResumeLayout(false);
            this.groupBox.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownBuffers)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownStacks)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownFrames)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Button buttonLive;
        private System.Windows.Forms.GroupBox groupBox;
        private System.Windows.Forms.NumericUpDown numericUpDownFrames;
        private System.Windows.Forms.TextBox textBoxName;
        private System.Windows.Forms.TextBox textBoxPath;
        private System.Windows.Forms.Label labelFrames;
        private System.Windows.Forms.Label labelName;
        private System.Windows.Forms.Label labelPath;
        private System.Windows.Forms.Button buttonPath;
        private System.Windows.Forms.Button buttonSave;
        private System.Windows.Forms.ComboBox comboBoxFormat;
        private System.Windows.Forms.NumericUpDown numericUpDownStacks;
        private System.Windows.Forms.Label label1;
        private System.Windows.Forms.Label labelStacks;
        private System.Windows.Forms.NumericUpDown numericUpDownBuffers;
        private System.Windows.Forms.Label label2;
        private System.Windows.Forms.Label label3;
    }
}
