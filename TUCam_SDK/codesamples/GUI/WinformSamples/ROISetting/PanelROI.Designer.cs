
namespace ROISetting
{
    partial class PanelROI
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
            this.textBoxHeight = new System.Windows.Forms.TextBox();
            this.textBoxStartY = new System.Windows.Forms.TextBox();
            this.textBoxWidth = new System.Windows.Forms.TextBox();
            this.textBoxStartX = new System.Windows.Forms.TextBox();
            this.labelHeight = new System.Windows.Forms.Label();
            this.LabelStartY = new System.Windows.Forms.Label();
            this.labelWidth = new System.Windows.Forms.Label();
            this.LabelStartX = new System.Windows.Forms.Label();
            this.buttonSetROI = new System.Windows.Forms.Button();
            this.buttonLive = new System.Windows.Forms.Button();
            this.groupBox1.SuspendLayout();
            this.SuspendLayout();
            // 
            // groupBox1
            // 
            this.groupBox1.Controls.Add(this.textBoxHeight);
            this.groupBox1.Controls.Add(this.textBoxStartY);
            this.groupBox1.Controls.Add(this.textBoxWidth);
            this.groupBox1.Controls.Add(this.textBoxStartX);
            this.groupBox1.Controls.Add(this.labelHeight);
            this.groupBox1.Controls.Add(this.LabelStartY);
            this.groupBox1.Controls.Add(this.labelWidth);
            this.groupBox1.Controls.Add(this.LabelStartX);
            this.groupBox1.Controls.Add(this.buttonSetROI);
            this.groupBox1.Location = new System.Drawing.Point(5, 41);
            this.groupBox1.Name = "groupBox1";
            this.groupBox1.Size = new System.Drawing.Size(287, 159);
            this.groupBox1.TabIndex = 0;
            this.groupBox1.TabStop = false;
            // 
            // textBoxHeight
            // 
            this.textBoxHeight.Location = new System.Drawing.Point(211, 105);
            this.textBoxHeight.Name = "textBoxHeight";
            this.textBoxHeight.Size = new System.Drawing.Size(64, 21);
            this.textBoxHeight.TabIndex = 2;
            this.textBoxHeight.Text = "200";
            // 
            // textBoxStartY
            // 
            this.textBoxStartY.Location = new System.Drawing.Point(211, 65);
            this.textBoxStartY.Name = "textBoxStartY";
            this.textBoxStartY.Size = new System.Drawing.Size(64, 21);
            this.textBoxStartY.TabIndex = 2;
            this.textBoxStartY.Text = "0";
            // 
            // textBoxWidth
            // 
            this.textBoxWidth.Location = new System.Drawing.Point(66, 106);
            this.textBoxWidth.Name = "textBoxWidth";
            this.textBoxWidth.Size = new System.Drawing.Size(66, 21);
            this.textBoxWidth.TabIndex = 2;
            this.textBoxWidth.Text = "200";
            // 
            // textBoxStartX
            // 
            this.textBoxStartX.Location = new System.Drawing.Point(67, 64);
            this.textBoxStartX.Name = "textBoxStartX";
            this.textBoxStartX.Size = new System.Drawing.Size(65, 21);
            this.textBoxStartX.TabIndex = 2;
            this.textBoxStartX.Text = "0";
            // 
            // labelHeight
            // 
            this.labelHeight.Location = new System.Drawing.Point(150, 104);
            this.labelHeight.Name = "labelHeight";
            this.labelHeight.Size = new System.Drawing.Size(54, 23);
            this.labelHeight.TabIndex = 1;
            this.labelHeight.Text = "Height";
            this.labelHeight.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.labelHeight.UseMnemonic = false;
            // 
            // LabelStartY
            // 
            this.LabelStartY.Location = new System.Drawing.Point(150, 64);
            this.LabelStartY.Name = "LabelStartY";
            this.LabelStartY.Size = new System.Drawing.Size(54, 23);
            this.LabelStartY.TabIndex = 1;
            this.LabelStartY.Text = "StartY";
            this.LabelStartY.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.LabelStartY.UseMnemonic = false;
            // 
            // labelWidth
            // 
            this.labelWidth.Location = new System.Drawing.Point(5, 105);
            this.labelWidth.Name = "labelWidth";
            this.labelWidth.Size = new System.Drawing.Size(47, 23);
            this.labelWidth.TabIndex = 1;
            this.labelWidth.Text = "Width";
            this.labelWidth.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.labelWidth.UseMnemonic = false;
            // 
            // LabelStartX
            // 
            this.LabelStartX.Location = new System.Drawing.Point(6, 63);
            this.LabelStartX.Name = "LabelStartX";
            this.LabelStartX.Size = new System.Drawing.Size(54, 23);
            this.LabelStartX.TabIndex = 1;
            this.LabelStartX.Text = "StartX";
            this.LabelStartX.TextAlign = System.Drawing.ContentAlignment.MiddleCenter;
            this.LabelStartX.UseMnemonic = false;
            // 
            // buttonSetROI
            // 
            this.buttonSetROI.Location = new System.Drawing.Point(8, 20);
            this.buttonSetROI.Name = "buttonSetROI";
            this.buttonSetROI.Size = new System.Drawing.Size(75, 23);
            this.buttonSetROI.TabIndex = 0;
            this.buttonSetROI.Text = "SetROI";
            this.buttonSetROI.UseVisualStyleBackColor = true;
            this.buttonSetROI.Click += new System.EventHandler(this.buttonSetROI_Click);
            // 
            // buttonLive
            // 
            this.buttonLive.Location = new System.Drawing.Point(6, 12);
            this.buttonLive.Name = "buttonLive";
            this.buttonLive.Size = new System.Drawing.Size(75, 23);
            this.buttonLive.TabIndex = 1;
            this.buttonLive.Text = "Live";
            this.buttonLive.UseVisualStyleBackColor = true;
            this.buttonLive.Click += new System.EventHandler(this.buttonLive_Click);
            // 
            // PanelROI
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 12F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.Controls.Add(this.buttonLive);
            this.Controls.Add(this.groupBox1);
            this.Name = "PanelROI";
            this.Size = new System.Drawing.Size(300, 220);
            this.groupBox1.ResumeLayout(false);
            this.groupBox1.PerformLayout();
            this.ResumeLayout(false);

        }

        #endregion

        private System.Windows.Forms.GroupBox groupBox1;
        private System.Windows.Forms.TextBox textBoxHeight;
        private System.Windows.Forms.TextBox textBoxStartY;
        private System.Windows.Forms.TextBox textBoxWidth;
        private System.Windows.Forms.TextBox textBoxStartX;
        private System.Windows.Forms.Label labelHeight;
        private System.Windows.Forms.Label LabelStartY;
        private System.Windows.Forms.Label labelWidth;
        private System.Windows.Forms.Label LabelStartX;
        private System.Windows.Forms.Button buttonSetROI;
        private System.Windows.Forms.Button buttonLive;
    }
}
