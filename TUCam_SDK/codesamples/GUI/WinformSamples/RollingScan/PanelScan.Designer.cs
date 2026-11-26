
namespace RollingScan
{
    partial class PanelScan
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
            this.textBoxRollingSpeed = new System.Windows.Forms.TextBox();
            this.textBoxSlitHeight = new System.Windows.Forms.TextBox();
            this.textBoxDelay = new System.Windows.Forms.TextBox();
            this.trackBarSlitHeight = new System.Windows.Forms.TrackBar();
            this.trackBarDelay = new System.Windows.Forms.TrackBar();
            this.comboBoxReset = new System.Windows.Forms.ComboBox();
            this.comboBoxReadoutDirection = new System.Windows.Forms.ComboBox();
            this.comboBoxStatus = new System.Windows.Forms.ComboBox();
            this.labelSpeed = new System.Windows.Forms.Label();
            this.labelUnit = new System.Windows.Forms.Label();
            this.labelHeight = new System.Windows.Forms.Label();
            this.labelDelay = new System.Windows.Forms.Label();
            this.labelReset = new System.Windows.Forms.Label();
            this.labelDirection = new System.Windows.Forms.Label();
            this.labelStatus = new System.Windows.Forms.Label();
            this.groupBox1.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarSlitHeight)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarDelay)).BeginInit();
            this.SuspendLayout();
            // 
            // buttonLive
            // 
            this.buttonLive.Location = new System.Drawing.Point(13, 12);
            this.buttonLive.Name = "buttonLive";
            this.buttonLive.Size = new System.Drawing.Size(75, 23);
            this.buttonLive.TabIndex = 1;
            this.buttonLive.Text = "Live";
            this.buttonLive.UseVisualStyleBackColor = true;
            this.buttonLive.Click += new System.EventHandler(this.buttonLive_Click);
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.textBoxRollingSpeed);
            this.groupBox1.Controls.Add(this.textBoxSlitHeight);
            this.groupBox1.Controls.Add(this.textBoxDelay);
            this.groupBox1.Controls.Add(this.trackBarSlitHeight);
            this.groupBox1.Controls.Add(this.trackBarDelay);
            this.groupBox1.Controls.Add(this.comboBoxReset);
            this.groupBox1.Controls.Add(this.comboBoxReadoutDirection);
            this.groupBox1.Controls.Add(this.comboBoxStatus);
            this.groupBox1.Controls.Add(this.labelSpeed);
            this.groupBox1.Controls.Add(this.labelUnit);
            this.groupBox1.Controls.Add(this.labelHeight);
            this.groupBox1.Controls.Add(this.labelDelay);
            this.groupBox1.Controls.Add(this.labelReset);
            this.groupBox1.Controls.Add(this.labelDirection);
            this.groupBox1.Controls.Add(this.labelStatus);
            this.groupBox1.Location = new System.Drawing.Point(10, 41);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(305, 232);
            this.groupBox1.TabIndex = 2;
            this.groupBox1.TabStop = false;
            // 
            // textBoxRollingSpeed
            // 
            this.textBoxRollingSpeed.Location = new System.Drawing.Point(119, 118);
            this.textBoxRollingSpeed.Name = "textBoxRollingSpeed";
            this.textBoxRollingSpeed.Size = new System.Drawing.Size(109, 21);
            this.textBoxRollingSpeed.TabIndex = 3;
            // 
            // textBoxSlitHeight
            // 
            this.textBoxSlitHeight.Location = new System.Drawing.Point(234, 83);
            this.textBoxSlitHeight.Name = "textBoxSlitHeight";
            this.textBoxSlitHeight.Size = new System.Drawing.Size(65, 21);
            this.textBoxSlitHeight.TabIndex = 3;
            // 
            // textBoxDelay
            // 
            this.textBoxDelay.Location = new System.Drawing.Point(234, 52);
            this.textBoxDelay.Name = "textBoxDelay";
            this.textBoxDelay.Size = new System.Drawing.Size(65, 21);
            this.textBoxDelay.TabIndex = 3;
            // 
            // trackBarSlitHeight
            // 
            this.trackBarSlitHeight.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarSlitHeight.Location = new System.Drawing.Point(112, 85);
            this.trackBarSlitHeight.Name = "trackBarSlitHeight";
            this.trackBarSlitHeight.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.trackBarSlitHeight.Size = new System.Drawing.Size(116, 45);
            this.trackBarSlitHeight.TabIndex = 2;
            this.trackBarSlitHeight.TickStyle = System.Windows.Forms.TickStyle.None;
            // 
            // trackBarDelay
            // 
            this.trackBarDelay.Cursor = System.Windows.Forms.Cursors.Default;
            this.trackBarDelay.Location = new System.Drawing.Point(112, 52);
            this.trackBarDelay.Name = "trackBarDelay";
            this.trackBarDelay.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.trackBarDelay.Size = new System.Drawing.Size(116, 45);
            this.trackBarDelay.TabIndex = 2;
            this.trackBarDelay.TickStyle = System.Windows.Forms.TickStyle.None;
            // 
            // comboBoxReset
            // 
            this.comboBoxReset.FormattingEnabled = true;
            this.comboBoxReset.Location = new System.Drawing.Point(118, 187);
            this.comboBoxReset.Name = "comboBoxReset";
            this.comboBoxReset.Size = new System.Drawing.Size(109, 20);
            this.comboBoxReset.TabIndex = 1;
            // 
            // comboBoxReadoutDirection
            // 
            this.comboBoxReadoutDirection.FormattingEnabled = true;
            this.comboBoxReadoutDirection.Location = new System.Drawing.Point(119, 153);
            this.comboBoxReadoutDirection.Name = "comboBoxReadoutDirection";
            this.comboBoxReadoutDirection.Size = new System.Drawing.Size(109, 20);
            this.comboBoxReadoutDirection.TabIndex = 1;
            // 
            // comboBoxStatus
            // 
            this.comboBoxStatus.FormattingEnabled = true;
            this.comboBoxStatus.Location = new System.Drawing.Point(119, 23);
            this.comboBoxStatus.Name = "comboBoxStatus";
            this.comboBoxStatus.Size = new System.Drawing.Size(109, 20);
            this.comboBoxStatus.TabIndex = 1;
            // 
            // labelSpeed
            // 
            this.labelSpeed.Location = new System.Drawing.Point(2, 118);
            this.labelSpeed.Name = "labelSpeed";
            this.labelSpeed.Size = new System.Drawing.Size(110, 23);
            this.labelSpeed.TabIndex = 0;
            this.labelSpeed.Text = "Rolling Speed";
            this.labelSpeed.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelUnit
            // 
            this.labelUnit.Location = new System.Drawing.Point(234, 118);
            this.labelUnit.Name = "labelUnit";
            this.labelUnit.Size = new System.Drawing.Size(65, 23);
            this.labelUnit.TabIndex = 0;
            this.labelUnit.Text = "μs/row";
            this.labelUnit.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // labelHeight
            // 
            this.labelHeight.Location = new System.Drawing.Point(2, 82);
            this.labelHeight.Name = "labelHeight";
            this.labelHeight.Size = new System.Drawing.Size(110, 23);
            this.labelHeight.TabIndex = 0;
            this.labelHeight.Text = "Slit Height";
            this.labelHeight.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelDelay
            // 
            this.labelDelay.Location = new System.Drawing.Point(2, 52);
            this.labelDelay.Name = "labelDelay";
            this.labelDelay.Size = new System.Drawing.Size(110, 23);
            this.labelDelay.TabIndex = 0;
            this.labelDelay.Text = "Line Time Delay";
            this.labelDelay.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelReset
            // 
            this.labelReset.Location = new System.Drawing.Point(1, 185);
            this.labelReset.Name = "labelReset";
            this.labelReset.Size = new System.Drawing.Size(110, 23);
            this.labelReset.TabIndex = 0;
            this.labelReset.Text = "Readout Dir Reset";
            this.labelReset.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelDirection
            // 
            this.labelDirection.Location = new System.Drawing.Point(2, 151);
            this.labelDirection.Name = "labelDirection";
            this.labelDirection.Size = new System.Drawing.Size(110, 23);
            this.labelDirection.TabIndex = 0;
            this.labelDirection.Text = "Readout Direction";
            this.labelDirection.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelStatus
            // 
            this.labelStatus.Location = new System.Drawing.Point(2, 21);
            this.labelStatus.Name = "labelStatus";
            this.labelStatus.Size = new System.Drawing.Size(110, 23);
            this.labelStatus.TabIndex = 0;
            this.labelStatus.Text = "Status";
            this.labelStatus.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // PanelScan
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.groupBox1);
            this.Controls.Add(this.buttonLive);
            this.Name = "PanelScan";
            this.Size = new System.Drawing.Size(328, 292);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarSlitHeight)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.trackBarDelay)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Button buttonLive;
        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.ComboBox comboBoxStatus;
        private System.Windows.Forms.Label labelDelay;
        private System.Windows.Forms.Label labelStatus;
        private System.Windows.Forms.TextBox textBoxRollingSpeed;
        private System.Windows.Forms.TextBox textBoxSlitHeight;
        private System.Windows.Forms.TextBox textBoxDelay;
        private System.Windows.Forms.TrackBar trackBarSlitHeight;
        private System.Windows.Forms.TrackBar trackBarDelay;
        private System.Windows.Forms.ComboBox comboBoxReset;
        private System.Windows.Forms.ComboBox comboBoxReadoutDirection;
        private System.Windows.Forms.Label labelSpeed;
        private System.Windows.Forms.Label labelUnit;
        private System.Windows.Forms.Label labelHeight;
        private System.Windows.Forms.Label labelReset;
        private System.Windows.Forms.Label labelDirection;
    }
}
