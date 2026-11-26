
namespace SingleCamera
{
    partial class PanelInfomation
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
            this.busVersion = new System.Windows.Forms.Label();
            this.BUSType = new System.Windows.Forms.Label();
            this.labelFMValue = new System.Windows.Forms.Label();
            this.labelFirmware = new System.Windows.Forms.Label();
            this.labelSNValue = new System.Windows.Forms.Label();
            this.labelSN = new System.Windows.Forms.Label();
            this.comboBoxCameraList = new System.Windows.Forms.ComboBox();
            this.OpenButton = new System.Windows.Forms.Button();
            this.groupBox1.SuspendLayout();
            this.SuspendLayout();
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.busVersion);
            this.groupBox1.Controls.Add(this.BUSType);
            this.groupBox1.Controls.Add(this.labelFMValue);
            this.groupBox1.Controls.Add(this.labelFirmware);
            this.groupBox1.Controls.Add(this.labelSNValue);
            this.groupBox1.Controls.Add(this.labelSN);
            this.groupBox1.Controls.Add(this.comboBoxCameraList);
            this.groupBox1.Controls.Add(this.OpenButton);
            this.groupBox1.Location = new System.Drawing.Point(10, 3);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(280, 150);
            this.groupBox1.TabIndex = 0;
            this.groupBox1.TabStop = false;
            // 
            // busVersion
            // 
            this.busVersion.Location = new System.Drawing.Point(153, 118);
            this.busVersion.Name = "busVersion";
            this.busVersion.Size = new System.Drawing.Size(100, 23);
            this.busVersion.TabIndex = 7;
            this.busVersion.Text = "2.0";
            this.busVersion.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // BUSType
            // 
            this.BUSType.Location = new System.Drawing.Point(11, 118);
            this.BUSType.Name = "BUSType";
            this.BUSType.Size = new System.Drawing.Size(100, 23);
            this.BUSType.TabIndex = 6;
            this.BUSType.Text = "USB";
            this.BUSType.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelFMValue
            // 
            this.labelFMValue.AutoSize = true;
            this.labelFMValue.Location = new System.Drawing.Point(153, 93);
            this.labelFMValue.Name = "labelFMValue";
            this.labelFMValue.Size = new System.Drawing.Size(53, 12);
            this.labelFMValue.TabIndex = 5;
            this.labelFMValue.Text = "V1.0.0.0";
            this.labelFMValue.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // labelFirmware
            // 
            this.labelFirmware.Location = new System.Drawing.Point(5, 88);
            this.labelFirmware.Name = "labelFirmware";
            this.labelFirmware.Size = new System.Drawing.Size(106, 23);
            this.labelFirmware.TabIndex = 4;
            this.labelFirmware.Text = "Firmware Version";
            this.labelFirmware.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelSNValue
            // 
            this.labelSNValue.Location = new System.Drawing.Point(151, 61);
            this.labelSNValue.Name = "labelSNValue";
            this.labelSNValue.Size = new System.Drawing.Size(121, 23);
            this.labelSNValue.TabIndex = 3;
            this.labelSNValue.Text = "SNXXXXXXXXXXXXXXX";
            this.labelSNValue.TextAlign = System.Drawing.ContentAlignment.MiddleLeft;
            // 
            // labelSN
            // 
            this.labelSN.Location = new System.Drawing.Point(23, 61);
            this.labelSN.Name = "labelSN";
            this.labelSN.Size = new System.Drawing.Size(88, 23);
            this.labelSN.TabIndex = 2;
            this.labelSN.Text = "Serial Number";
            this.labelSN.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // comboBoxCameraList
            // 
            this.comboBoxCameraList.FormattingEnabled = true;
            this.comboBoxCameraList.Location = new System.Drawing.Point(151, 24);
            this.comboBoxCameraList.Name = "comboBoxCameraList";
            this.comboBoxCameraList.Size = new System.Drawing.Size(121, 20);
            this.comboBoxCameraList.TabIndex = 1;
            // 
            // OpenButton
            // 
            this.OpenButton.Location = new System.Drawing.Point(36, 21);
            this.OpenButton.Name = "OpenButton";
            this.OpenButton.Size = new System.Drawing.Size(75, 23);
            this.OpenButton.TabIndex = 0;
            this.OpenButton.Text = "Open";
            this.OpenButton.UseVisualStyleBackColor = true;
            this.OpenButton.Click += new System.EventHandler(this.OpenButton_Click);
            // 
            // PanelInfomation
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.groupBox1);
            this.Name = "PanelInfomation";
            this.Size = new System.Drawing.Size(300, 160);
            this.Load += new System.EventHandler(this.UserControl1_Load);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.Label busVersion;
        private System.Windows.Forms.Label BUSType;
        private System.Windows.Forms.Label labelFMValue;
        private System.Windows.Forms.Label labelFirmware;
        private System.Windows.Forms.Label labelSNValue;
        private System.Windows.Forms.Label labelSN;
        private System.Windows.Forms.ComboBox comboBoxCameraList;
        private System.Windows.Forms.Button OpenButton;
    }
}
