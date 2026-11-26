using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using GenICamAttribute.Module;

namespace GenICamAttribute
{
    public partial class PanelAttributeStream : UserControl
    {
        HelperCamera m_helperCamera;
        public PanelAttributeStream()
        {
            InitializeComponent();
        }

        public void SetCameraHelperPointer(HelperCamera helperCamera)
        {
            this.m_helperCamera = helperCamera;
        }

        public void InitPropertyGridContorl()
        {

        }

    }
}
