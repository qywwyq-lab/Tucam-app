
namespace GPSSetting
{
    partial class PanelGPS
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
            this.numericUpDownSec = new System.Windows.Forms.NumericUpDown();
            this.buttonApply = new System.Windows.Forms.Button();
            this.buttonGPSStart = new System.Windows.Forms.Button();
            this.numericUpDownMin = new System.Windows.Forms.NumericUpDown();
            this.numericUpDownHour = new System.Windows.Forms.NumericUpDown();
            this.labelUS = new System.Windows.Forms.Label();
            this.labelMS = new System.Windows.Forms.Label();
            this.labelTriggerStart = new System.Windows.Forms.Label();
            this.labelHour = new System.Windows.Forms.Label();
            this.textBoxAltitude = new System.Windows.Forms.TextBox();
            this.textBoxLatitude = new System.Windows.Forms.TextBox();
            this.textBoxLongitude = new System.Windows.Forms.TextBox();
            this.textBoxInterval = new System.Windows.Forms.TextBox();
            this.textBoxFrameNum = new System.Windows.Forms.TextBox();
            this.textBoxTime = new System.Windows.Forms.TextBox();
            this.labelAltitude = new System.Windows.Forms.Label();
            this.labelLatitude = new System.Windows.Forms.Label();
            this.labelLongtitude = new System.Windows.Forms.Label();
            this.labelTriggerInterval = new System.Windows.Forms.Label();
            this.labelTriggerFrameNumber = new System.Windows.Forms.Label();
            this.labelTime = new System.Windows.Forms.Label();
            this.groupBox.SuspendLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownSec)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownMin)).BeginInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownHour)).BeginInit();
            this.SuspendLayout();
            // 
            // buttonLive
            // 
            this.buttonLive.Location = new System.Drawing.Point(12, 12);
            this.buttonLive.Name = "buttonLive";
            this.buttonLive.Size = new System.Drawing.Size(75, 23);
            this.buttonLive.TabIndex = 0;
            this.buttonLive.Text = "Live";
            this.buttonLive.UseVisualStyleBackColor = true;
            this.buttonLive.Click += new System.EventHandler(this.buttonLive_Click);
            // 
            // groupBox
            // 
            this.groupBox.Controls.Add(this.numericUpDownSec);
            this.groupBox.Controls.Add(this.buttonApply);
            this.groupBox.Controls.Add(this.buttonGPSStart);
            this.groupBox.Controls.Add(this.numericUpDownMin);
            this.groupBox.Controls.Add(this.numericUpDownHour);
            this.groupBox.Controls.Add(this.labelUS);
            this.groupBox.Controls.Add(this.labelMS);
            this.groupBox.Controls.Add(this.labelTriggerStart);
            this.groupBox.Controls.Add(this.labelHour);
            this.groupBox.Controls.Add(this.textBoxAltitude);
            this.groupBox.Controls.Add(this.textBoxLatitude);
            this.groupBox.Controls.Add(this.textBoxLongitude);
            this.groupBox.Controls.Add(this.textBoxInterval);
            this.groupBox.Controls.Add(this.textBoxFrameNum);
            this.groupBox.Controls.Add(this.textBoxTime);
            this.groupBox.Controls.Add(this.labelAltitude);
            this.groupBox.Controls.Add(this.labelLatitude);
            this.groupBox.Controls.Add(this.labelLongtitude);
            this.groupBox.Controls.Add(this.labelTriggerInterval);
            this.groupBox.Controls.Add(this.labelTriggerFrameNumber);
            this.groupBox.Controls.Add(this.labelTime);
            this.groupBox.Location = new System.Drawing.Point(12, 46);
            this.groupBox.Name = "groupBox";
            this.groupBox.Size = new System.Drawing.Size(275, 323);
            this.groupBox.TabIndex = 1;
            this.groupBox.TabStop = false;
            // 
            // numericUpDownSec
            // 
            this.numericUpDownSec.Location = new System.Drawing.Point(209, 172);
            this.numericUpDownSec.Maximum = new decimal(new int[] {
            59,
            0,
            0,
            0});
            this.numericUpDownSec.Name = "numericUpDownSec";
            this.numericUpDownSec.Size = new System.Drawing.Size(60, 21);
            this.numericUpDownSec.TabIndex = 7;
            // 
            // buttonApply
            // 
            this.buttonApply.Location = new System.Drawing.Point(160, 279);
            this.buttonApply.Name = "buttonApply";
            this.buttonApply.Size = new System.Drawing.Size(75, 23);
            this.buttonApply.TabIndex = 0;
            this.buttonApply.Text = "Apply";
            this.buttonApply.UseVisualStyleBackColor = true;
            this.buttonApply.Click += new System.EventHandler(this.buttonApply_Click);
            // 
            // buttonGPSStart
            // 
            this.buttonGPSStart.Location = new System.Drawing.Point(49, 279);
            this.buttonGPSStart.Name = "buttonGPSStart";
            this.buttonGPSStart.Size = new System.Drawing.Size(75, 23);
            this.buttonGPSStart.TabIndex = 0;
            this.buttonGPSStart.Text = "GPS Start";
            this.buttonGPSStart.UseVisualStyleBackColor = true;
            this.buttonGPSStart.Click += new System.EventHandler(this.buttonGPSStart_Click);
            // 
            // numericUpDownMin
            // 
            this.numericUpDownMin.Location = new System.Drawing.Point(144, 172);
            this.numericUpDownMin.Maximum = new decimal(new int[] {
            59,
            0,
            0,
            0});
            this.numericUpDownMin.Name = "numericUpDownMin";
            this.numericUpDownMin.Size = new System.Drawing.Size(60, 21);
            this.numericUpDownMin.TabIndex = 8;
            // 
            // numericUpDownHour
            // 
            this.numericUpDownHour.Location = new System.Drawing.Point(78, 172);
            this.numericUpDownHour.Maximum = new decimal(new int[] {
            59,
            0,
            0,
            0});
            this.numericUpDownHour.Name = "numericUpDownHour";
            this.numericUpDownHour.Size = new System.Drawing.Size(60, 21);
            this.numericUpDownHour.TabIndex = 9;
            // 
            // labelUS
            // 
            this.labelUS.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelUS.Location = new System.Drawing.Point(207, 153);
            this.labelUS.Name = "labelUS";
            this.labelUS.Size = new System.Drawing.Size(60, 18);
            this.labelUS.TabIndex = 3;
            this.labelUS.Text = "Sec";
            this.labelUS.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // labelMS
            // 
            this.labelMS.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelMS.Location = new System.Drawing.Point(144, 153);
            this.labelMS.Name = "labelMS";
            this.labelMS.Size = new System.Drawing.Size(57, 18);
            this.labelMS.TabIndex = 4;
            this.labelMS.Text = "Min";
            this.labelMS.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // labelTriggerStart
            // 
            this.labelTriggerStart.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelTriggerStart.Location = new System.Drawing.Point(-2, 169);
            this.labelTriggerStart.Name = "labelTriggerStart";
            this.labelTriggerStart.Size = new System.Drawing.Size(78, 23);
            this.labelTriggerStart.TabIndex = 5;
            this.labelTriggerStart.Text = "Trigger Start:";
            this.labelTriggerStart.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelHour
            // 
            this.labelHour.Font = new System.Drawing.Font("宋体", 7.5F, System.Drawing.FontStyle.Regular, System.Drawing.GraphicsUnit.Point, ((byte)(134)));
            this.labelHour.Location = new System.Drawing.Point(81, 153);
            this.labelHour.Name = "labelHour";
            this.labelHour.Size = new System.Drawing.Size(56, 18);
            this.labelHour.TabIndex = 6;
            this.labelHour.Text = "Hour";
            this.labelHour.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            // 
            // textBoxAltitude
            // 
            this.textBoxAltitude.Location = new System.Drawing.Point(142, 123);
            this.textBoxAltitude.Name = "textBoxAltitude";
            this.textBoxAltitude.Size = new System.Drawing.Size(127, 21);
            this.textBoxAltitude.TabIndex = 1;
            // 
            // textBoxLatitude
            // 
            this.textBoxLatitude.Location = new System.Drawing.Point(142, 89);
            this.textBoxLatitude.Name = "textBoxLatitude";
            this.textBoxLatitude.Size = new System.Drawing.Size(127, 21);
            this.textBoxLatitude.TabIndex = 1;
            // 
            // textBoxLongitude
            // 
            this.textBoxLongitude.Location = new System.Drawing.Point(142, 55);
            this.textBoxLongitude.Name = "textBoxLongitude";
            this.textBoxLongitude.Size = new System.Drawing.Size(127, 21);
            this.textBoxLongitude.TabIndex = 1;
            // 
            // textBoxInterval
            // 
            this.textBoxInterval.Location = new System.Drawing.Point(153, 245);
            this.textBoxInterval.Name = "textBoxInterval";
            this.textBoxInterval.Size = new System.Drawing.Size(69, 21);
            this.textBoxInterval.TabIndex = 1;
            this.textBoxInterval.Text = "0";
            // 
            // textBoxFrameNum
            // 
            this.textBoxFrameNum.Location = new System.Drawing.Point(153, 212);
            this.textBoxFrameNum.Name = "textBoxFrameNum";
            this.textBoxFrameNum.Size = new System.Drawing.Size(69, 21);
            this.textBoxFrameNum.TabIndex = 1;
            this.textBoxFrameNum.Text = "0";
            // 
            // textBoxTime
            // 
            this.textBoxTime.Location = new System.Drawing.Point(142, 22);
            this.textBoxTime.Name = "textBoxTime";
            this.textBoxTime.Size = new System.Drawing.Size(127, 21);
            this.textBoxTime.TabIndex = 1;
            // 
            // labelAltitude
            // 
            this.labelAltitude.Location = new System.Drawing.Point(7, 122);
            this.labelAltitude.Name = "labelAltitude";
            this.labelAltitude.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.labelAltitude.Size = new System.Drawing.Size(130, 23);
            this.labelAltitude.TabIndex = 0;
            this.labelAltitude.Text = "Altitude:";
            this.labelAltitude.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelLatitude
            // 
            this.labelLatitude.Location = new System.Drawing.Point(7, 88);
            this.labelLatitude.Name = "labelLatitude";
            this.labelLatitude.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.labelLatitude.Size = new System.Drawing.Size(130, 23);
            this.labelLatitude.TabIndex = 0;
            this.labelLatitude.Text = "Latitude:";
            this.labelLatitude.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelLongtitude
            // 
            this.labelLongtitude.Location = new System.Drawing.Point(7, 54);
            this.labelLongtitude.Name = "labelLongtitude";
            this.labelLongtitude.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.labelLongtitude.Size = new System.Drawing.Size(130, 23);
            this.labelLongtitude.TabIndex = 0;
            this.labelLongtitude.Text = "Longitude:";
            this.labelLongtitude.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelTriggerInterval
            // 
            this.labelTriggerInterval.Location = new System.Drawing.Point(7, 244);
            this.labelTriggerInterval.Name = "labelTriggerInterval";
            this.labelTriggerInterval.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.labelTriggerInterval.Size = new System.Drawing.Size(145, 23);
            this.labelTriggerInterval.TabIndex = 0;
            this.labelTriggerInterval.Text = "Trigger Interval(μs):";
            this.labelTriggerInterval.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelTriggerFrameNumber
            // 
            this.labelTriggerFrameNumber.Location = new System.Drawing.Point(7, 211);
            this.labelTriggerFrameNumber.Name = "labelTriggerFrameNumber";
            this.labelTriggerFrameNumber.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.labelTriggerFrameNumber.Size = new System.Drawing.Size(145, 23);
            this.labelTriggerFrameNumber.TabIndex = 0;
            this.labelTriggerFrameNumber.Text = "Trigger Frame Number:";
            this.labelTriggerFrameNumber.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // labelTime
            // 
            this.labelTime.Location = new System.Drawing.Point(7, 21);
            this.labelTime.Name = "labelTime";
            this.labelTime.RightToLeft = System.Windows.Forms.RightToLeft.No;
            this.labelTime.Size = new System.Drawing.Size(130, 23);
            this.labelTime.TabIndex = 0;
            this.labelTime.Text = "UTC Reference Time:";
            this.labelTime.TextAlign = System.Drawing.ContentAlignment.MiddleRight;
            // 
            // PanelGPS
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.groupBox);
            this.Controls.Add(this.buttonLive);
            this.Name = "PanelGPS";
            this.Size = new System.Drawing.Size(300, 384);
            this.groupBox.ResumeLayout(false);
            this.groupBox.PerformLayout();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownSec)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownMin)).EndInit();
            ((System.ComponentModel.ISupportInitialize)(this.numericUpDownHour)).EndInit();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.Button buttonLive;
        private System.Windows.Forms.GroupBox groupBox;
        private System.Windows.Forms.TextBox textBoxAltitude;
        private System.Windows.Forms.TextBox textBoxLatitude;
        private System.Windows.Forms.TextBox textBoxLongitude;
        private System.Windows.Forms.TextBox textBoxTime;
        private System.Windows.Forms.Label labelAltitude;
        private System.Windows.Forms.Label labelLatitude;
        private System.Windows.Forms.Label labelLongtitude;
        private System.Windows.Forms.Label labelTime;
        private System.Windows.Forms.NumericUpDown numericUpDownSec;
        private System.Windows.Forms.Button buttonApply;
        private System.Windows.Forms.Button buttonGPSStart;
        private System.Windows.Forms.NumericUpDown numericUpDownMin;
        private System.Windows.Forms.NumericUpDown numericUpDownHour;
        private System.Windows.Forms.Label labelUS;
        private System.Windows.Forms.Label labelMS;
        private System.Windows.Forms.Label labelTriggerStart;
        private System.Windows.Forms.Label labelHour;
        private System.Windows.Forms.TextBox textBoxInterval;
        private System.Windows.Forms.TextBox textBoxFrameNum;
        private System.Windows.Forms.Label labelTriggerInterval;
        private System.Windows.Forms.Label labelTriggerFrameNumber;
    }
}
