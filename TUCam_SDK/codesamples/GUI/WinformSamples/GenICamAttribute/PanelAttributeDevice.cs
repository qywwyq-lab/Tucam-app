using GenICamAttribute.Module;
using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using TUCAMERA;
using DynamicPropertyObject;
using System.Threading;

namespace GenICamAttribute
{

    public partial class PanelAttributeDevice : UserControl
    {
        public static int GENICAM_INTERFACE = 0x06;  // GenICam Interface

        HelperCamera m_helperCamera;
        int m_visible = 0;
        double m_temperature;
        TUCAM_ELEMENT m_node;
        TUCAM_ELEMENT m_triNode;       

        PropertyTarget m_propertyObject;
        Mutex m_mutexElement = new Mutex();
        Dictionary<string, string> m_mapTimer = new Dictionary<string, string>();
        Dictionary<string, string> m_mapUpdated = new Dictionary<string, string>();


        public PanelAttributeDevice()
        {
            InitializeComponent();
        }

        public void SetCameraHelperPointer(HelperCamera helperCamera)
        {
            this.m_helperCamera = helperCamera;
        }

        public void SetVisiable(int visiable)
        {
            m_visible = visiable;
        }


        public void UpdateValue()
        {
            PropertyGridUpdate("Root");
            propertyGrid.CollapseAllGridItems();
        }

        public void InitPropertyGridContorl()
        {
            // Parse the device features to the property grid control
            ParseFeatures();
            try
            {
                //this.propertyGrid1.SelectedObjects = propertyObjects;
                this.propertyGrid.SelectedObject = m_propertyObject;
                this.propertyGrid.PropertyValueChanged += PropertyGrid1_PropertyValueChanged;
                this.propertyGrid.SelectedGridItemChanged += PropertyGrid_SelectedGridItemChanged;
                this.propertyGrid.CollapseAllGridItems();
            }
            catch (Exception)
            {

                throw;
            }
        }

        private void PropertyGrid_SelectedGridItemChanged(object sender, SelectedGridItemChangedEventArgs e)
        {
            Console.WriteLine("PropertyGrid_SelectedGridItemChanged");
            GridItem changeItem = e.NewSelection;
            if (null == changeItem)
            {
                return;
            }
            TUCAM_OPEN opCam = m_helperCamera.GetHandleParameter();


            object value = changeItem.Value;
            DynPropertyDescriptor dynPropertyDescriptor = (DynPropertyDescriptor)changeItem.PropertyDescriptor;
            if (null == dynPropertyDescriptor)
            {
                return;
            }

            string name = changeItem.PropertyDescriptor.DisplayName;
            if (null == name)
            {
                return;
            }
            m_node.pName = Marshal.StringToHGlobalAnsi(name);


            m_mutexElement.WaitOne();
            TUCamera.TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, ref m_node, m_node.pName);
            m_mutexElement.ReleaseMutex();

            //Command Type
            if (TUELEM_TYPE.TU_ElemCommand != m_node.Type)
            {
                return;
            }

            TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref m_node);

        }

        private void PropertyGrid1_PropertyValueChanged(object s, PropertyValueChangedEventArgs e)
        {
            if (m_helperCamera == null)
            {
                return;
            }

            TUCAM_OPEN opCam = m_helperCamera.GetHandleParameter();

            GridItem changeItem = e.ChangedItem;
            if (null == changeItem)
            {
                return;
            }


            object value = changeItem.Value;
            DynPropertyDescriptor dynPropertyDescriptor = (DynPropertyDescriptor)changeItem.PropertyDescriptor;

            string name = changeItem.PropertyDescriptor.DisplayName;
            m_node.pName = Marshal.StringToHGlobalAnsi(name);

            m_mutexElement.WaitOne() ;
            TUCamera.TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, ref m_node, m_node.pName);
            m_mutexElement.ReleaseMutex();

            if (IntPtr.Zero == m_node.pName)
            {
                return;
            }

            bool isLiving = m_helperCamera.IsCapturing();

            // The parameter settings for the following feature nodes require disabling the data flow
            if (0 == string.Compare(name, "PixelFormat")
                || 0 == string.Compare(name, "DeviceReset")
                || 0 == string.Compare(name, "TriggerMode")
                || 0 == string.Compare(name, "ConnectionReset")
                || 0 == string.Compare(name, "Binning")
                || 0 == string.Compare(name, "BinningHorizontal")
                || 0 == string.Compare(name, "BinningVertical")
                || 0 == string.Compare(name, "Width")
                || 0 == string.Compare(name, "Height")
                || 0 == string.Compare(name, "OffsetX")
                || 0 == string.Compare(name, "OffsetY")
                || 0 == string.Compare(name, "Connection Config"))
            {
                if (isLiving)
                {
                    m_helperCamera.StopCapturing();
                    TUCAMERA.TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_STOP, 0, 0);
                }
            }

            m_mutexElement.WaitOne();
            var currentValue = ((PropertyTarget)this.propertyGrid.SelectedObject)[changeItem.PropertyDescriptor.DisplayName];
            //AttributeCollection attributes = DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties()[dynPropertyDescriptor.DisplayName].Attributes;

            switch (m_node.Type)
            {
                case TUELEM_TYPE.TU_ElemEnumeration:
                    {
                        IList<DynStandardValue> values = ((DynPropertyDescriptor)changeItem.PropertyDescriptor).StandardValues;
                        for (int i = 0; i <= values.Count; ++i)
                            {
                                 DynStandardValue standardValue = values[i];
                                if ((string)value == (string)standardValue.Value)
                                {
                                    m_node.uValue.t1.nVal = i;
                                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref m_node);
                                    break;
                                }
                            }
                        break;
                    }
                case TUELEM_TYPE.TU_ElemBoolean:
                    m_node.uValue.t1.nVal = (bool)value ? 1 : 0;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref m_node);
                   
                    break;

                case TUELEM_TYPE.TU_ElemCommand:
                case TUELEM_TYPE.TU_ElemInteger:
                    {
                        var valueText = (long)value;

                        m_node.uValue.t1.nVal = Math.Max(valueText, m_node.uValue.t1.nMin);
                        m_node.uValue.t1.nVal = Math.Min(m_node.uValue.t1.nVal, m_node.uValue.t1.nMax);
                        TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref m_node);
                    }
                    break;

                case TUELEM_TYPE.TU_ElemFloat:
                    m_node.uValue.t2.dbVal = (double)value;
                    TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref m_node);
                    break;

                case TUELEM_TYPE.TU_ElemRegister:
                case TUELEM_TYPE.TU_ElemString:
                    {
                        string valueText = (string)value;
                        m_node.pTransfer = Marshal.StringToHGlobalAnsi(valueText);
                        TUCamera.TUCAM_GenICam_SetElementValue(opCam.hIdxTUCam, ref m_node);
                    }
                    break;

                default: break;
            }

            m_mutexElement.ReleaseMutex();

            if (0 == string.Compare(name, "DeviceReset"))
            {
                //PostMessage(WM_MSG_CAMERA_RESET, NULL, NULL);
                return ;
            }

            if (0 == string.Compare(name, "ImageStamping") || 0 == string.Compare(name, "TimeStamp"))
            {
                m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_ENABLETIMESTAMP, (m_node.uValue.t1.nVal == 0 ? 1 : 0));
            }

            if (0 == string.Compare(name, "PixelFormat"))
            {
                // Refresh level range
            }

            UpdateTriggerValue(m_node);

            if (isLiving)
            {
                m_helperCamera.StartCapturing();
                TUCAMERA.TUCamera.PostMessage(this.ParentForm.Handle, HelperCamera.CAPTURE_START, 0, 0);
            }

            //PropertyGridUpdate(Marshal.PtrToStringAnsi(m_node.pName));

        }

        private void PropertyGridUpdate(string nodeName)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            TUCAM_OPEN opCam = m_helperCamera.GetHandleParameter();
            var name = nodeName;


            //TUCAM_ELEMENT node;
            var keys = m_mapUpdated.Keys;
            var enumerator = keys.GetEnumerator();
            
            propertyGrid.PropertyValueChanged -= PropertyGrid1_PropertyValueChanged;
            while (enumerator.MoveNext())
            {
                m_node.pName = Marshal.StringToHGlobalAnsi(enumerator.Current);
                if (null == m_node.pName)
                {
                    continue;
                }

                var currentValue = ((PropertyTarget)this.propertyGrid.SelectedObject)[enumerator.Current];

                m_mutexElement.WaitOne();
                TUCamera.TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, ref m_node, m_node.pName);
                m_mutexElement.ReleaseMutex();

                if (TUELEM_TYPE.TU_ElemString != m_node.Type)
                {
                    m_mutexElement.WaitOne();
                    TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref m_node);
                    m_mutexElement.ReleaseMutex();
                }

                nodeName = Marshal.PtrToStringAnsi(m_node.pName);

                bool readOnly = (TUACCESS_MODE.TU_AM_WO == m_node.Access || TUACCESS_MODE.TU_AM_RW == m_node.Access) ? true : false;


                if (Marshal.PtrToStringAnsi(m_node.pName) == name)
                {
                    continue;
                }

                // Access permissions for the current feature node
                switch (m_node.Access)
                {
                    case TUACCESS_MODE.TU_AM_WO:
                    case TUACCESS_MODE.TU_AM_RW:
                        readOnly = false;
                        if (m_node.Type == TUELEM_TYPE.TU_ElemInteger)
                        {
                            // not support
                            //             prop->EnableSpinControl(FALSE, (int)node.nMin, (int)node.nMax);
                        }
                        break;
                    case TUACCESS_MODE.TU_AM_NI:
                    case TUACCESS_MODE.TU_AM_NA:
                    case TUACCESS_MODE.TU_AM_RO:
                    default:
                        readOnly = true;
                        break;
                }


                bool browserAble = (int)m_node.Visibility <= m_visible;
                DynPropertyDescriptor dynProperty = (DynPropertyDescriptor)DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties()[0];
                //if (null == DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties()[nodeName])
                //{
                //    continue;
                //}
                if(!browserAble)
                {
                    continue;
                }

                var properties = DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties();
                foreach (DynPropertyDescriptor dynPropertyDescriptor in properties)
                {
                    if (dynPropertyDescriptor.Name == nodeName)
                    {
                        dynProperty = dynPropertyDescriptor; 
                    }
                }

                
                // Upate the property grid control value
                switch (m_node.Type)
                {

                    case TUELEM_TYPE.TU_ElemBoolean:
                        DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties().Remove(dynProperty);
                        m_propertyObject.AddProperty(nodeName,
                                                         nodeName,
                                                         dynProperty.Description,
                                                         m_node.uValue.t1.nVal == 0,
                                                         dynProperty.Category,
                                                         readOnly);
                        break;

                    case TUELEM_TYPE.TU_ElemInteger:
                        {

                            var val = Math.Min(Math.Max(m_node.uValue.t1.nVal, m_node.uValue.t1.nMin), m_node.uValue.t1.nMax);
                            
                            DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties().Remove(dynProperty);
                            m_propertyObject.AddProperty(nodeName,
                                                         nodeName,
                                                         dynProperty.Description,
                                                         val,
                                                         dynProperty.Category,
                                                         readOnly);
                        }
                        break;

                    case TUELEM_TYPE.TU_ElemFloat:
                        {
                            var val = Math.Min(Math.Max(m_node.uValue.t2.dbVal, m_node.uValue.t2.dbMin), m_node.uValue.t2.dbMax);
                            
                            DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties().Remove(dynProperty);
                            m_propertyObject.AddProperty(nodeName,
                                                         nodeName,
                                                         dynProperty.Description,
                                                         val,
                                                         dynProperty.Category,
                                                         readOnly);
                        }
                        break;

                    case TUELEM_TYPE.TU_ElemString:
                        {

                            m_node.pTransfer = Marshal.AllocHGlobal(8 * ((int)m_node.uValue.t1.nMax + 1));
                            m_mutexElement.WaitOne();
                            TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref m_node);
                            m_mutexElement.ReleaseMutex();

                            DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties().Remove(dynProperty);
                            m_propertyObject.AddProperty(nodeName,
                                                         nodeName,
                                                         dynProperty.Description,
                                                         Marshal.PtrToStringAnsi(m_node.pTransfer),
                                                         dynProperty.Category,
                                                         readOnly);
                        }
                        break;

                    case TUELEM_TYPE.TU_ElemEnumeration:
                        {
                            //prop->RemoveAllOptions();
                            //prop->AllowEdit(0);
                            string[] options = new string[m_node.uValue.t1.nMax];
                            string data = "";
                            for (int j = 0; j < m_node.uValue.t1.nMax; ++j)
                            {
                                data = Marshal.PtrToStringAnsi(Marshal.ReadIntPtr(m_node.pEntries, j * 8));
                                options[j] = data;
                            }

                            data = Marshal.PtrToStringAnsi(Marshal.ReadIntPtr(m_node.pEntries, (int)m_node.uValue.t1.nVal * 8));

                            DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties().Remove(dynProperty);
                            m_propertyObject.AddProperty(nodeName,
                                                         nodeName,
                                                         dynProperty.Description,
                                                         data,
                                                         dynProperty.Category,
                                                         readOnly,
                                                         options);
                        }
                        break;

                    case TUELEM_TYPE.TU_ElemCommand:
                    {
                        //prop->SetValue((_variant_t)(int)node.nVal);
                        var val = Math.Min(Math.Max(m_node.uValue.t1.nVal, m_node.uValue.t1.nMin), m_node.uValue.t1.nMax);

                        DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties().Remove(dynProperty);
                        m_propertyObject.AddProperty(nodeName,
                                                        nodeName,
                                                        dynProperty.Description,
                                                        val,
                                                        dynProperty.Category,
                                                        readOnly);
                        break;
                    }
                    case TUELEM_TYPE.TU_ElemRegister:
                    default: break;
                }

                if (Marshal.PtrToStringAnsi(m_node.pName) == "PixelFormat")
                {
                    // Refresh level range
                }

            }
            propertyGrid.Refresh();

            enumerator = keys.GetEnumerator();
            while (enumerator.MoveNext())
            {
                DynPropertyDescriptor dynProperty = (DynPropertyDescriptor)DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties()[0];
                var properties = DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties();
                foreach (DynPropertyDescriptor dynPropertyDescriptor in properties)
                {
                    if (dynPropertyDescriptor.Name == enumerator.Current)
                    {
                        dynProperty = dynPropertyDescriptor;
                    }
                }
                bool visiable = (int)m_node.Visibility <= m_visible;
                
                foreach(Attribute attribute in dynProperty.Attributes)
                {
                    if (attribute is BrowsableAttribute)
                    {
                        dynProperty.Attributes.Remove(attribute);
                    }
                }
                AttributeCollectionExtension.Add(dynProperty.Attributes, new BrowsableAttribute(visiable));

            }
            propertyGrid.PropertyValueChanged += PropertyGrid1_PropertyValueChanged;
        }

        void SetVisible(int visible) { m_visible = visible; }

        void ParseFeatures()
        {
            if (null == m_helperCamera)
            {
                return;
            }

            m_propertyObject = DynamicPropertyObject.DynamicPropertyObject.NewObject();
            TUCAM_OPEN opCam = m_helperCamera.GetHandleParameter();
            m_node.pName = Marshal.StringToHGlobalAnsi("Root");
            string displayName = "";
            string desc = "";
            int    level = 0;
            string category = "";
            bool   readOnly = false;

            PropertyTarget propertyTarget = DynamicPropertyObject.DynamicPropertyObject.NewObject();
            while (TUCAMRET.TUCAMRET_SUCCESS == TUCamera.TUCAM_GenICam_ElementAttrNext(opCam.hIdxTUCam, ref m_node, m_node.pName))
            {
                if (m_node.pName == IntPtr.Zero)
                {
                    return;
                }
                level = Math.Max(0, (int)m_node.Level);

                if (level > 15)
                {
                    continue;
                }

                readOnly = (m_node.Access == TUACCESS_MODE.TU_AM_WO || m_node.Access == TUACCESS_MODE.TU_AM_RO) ? true : false;
                switch (m_node.Type)
                {
                    case TUELEM_TYPE.TU_ElemCategory:
                        {
                            //create category feature node
                            level = Math.Max(0, (int)m_node.Level);
                            displayName = Marshal.PtrToStringAnsi(m_node.pDisplayName);
                            category = displayName;
                            desc = Marshal.PtrToStringAnsi(m_node.pDesc);
                            //m_propertyObject.AddProperty(displayName, displayName, desc, "", category);                           
                            break;
                        }
                    case TUELEM_TYPE.TU_ElemBoolean:
                        {
                            displayName = Marshal.PtrToStringAnsi(m_node.pDisplayName);
                            desc = Marshal.PtrToStringAnsi(m_node.pDesc);
                            m_propertyObject.AddProperty(displayName, displayName, desc, m_node.uValue.t1.nVal == 0? false : true, category, readOnly);
                            break;
                        }
                    case TUELEM_TYPE.TU_ElemInteger:
                        {
                            displayName = Marshal.PtrToStringAnsi(m_node.pDisplayName);
                            desc = Marshal.PtrToStringAnsi(m_node.pDesc);

                            string name = Marshal.PtrToStringAnsi(m_node.pName);                       
                            m_propertyObject.AddProperty(displayName, displayName, desc, m_node.uValue.t1.nVal, category, readOnly);

                            break;
                        }
                    case TUELEM_TYPE.TU_ElemFloat:
                        {
                            displayName = Marshal.PtrToStringAnsi(m_node.pDisplayName);
                            desc = Marshal.PtrToStringAnsi(m_node.pDesc);
                            string name = Marshal.PtrToStringAuto(m_node.pName);

                            m_propertyObject.AddProperty(displayName, displayName, desc, m_node.uValue.t2.dbVal, category, readOnly);
                            break;
                        }
                    case TUELEM_TYPE.TU_ElemString:
                        {
                            displayName = Marshal.PtrToStringAnsi(m_node.pDisplayName);
                            desc = Marshal.PtrToStringAnsi(m_node.pDesc);
                            string name = Marshal.PtrToStringAnsi(m_node.pName);
                            m_node.pTransfer = Marshal.AllocHGlobal((int)m_node.uValue.t1.nMax + 1);
                            TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref m_node);

                            m_propertyObject.AddProperty(displayName, displayName, desc, Marshal.PtrToStringAnsi(m_node.pTransfer), category, readOnly);

                            break;
                        }
                    case TUELEM_TYPE.TU_ElemEnumeration:
                        {
                            if (m_node.uValue.t1.nMax == 0)
                                break;

                            displayName = Marshal.PtrToStringAnsi(m_node.pDisplayName);
                            desc = Marshal.PtrToStringAnsi(m_node.pDesc);
                            string name = Marshal.PtrToStringAnsi(m_node.pName);

                            string[] options = new string[m_node.uValue.t1.nMax];
                            for (int i = 0; i < m_node.uValue.t1.nMax; i++)
                            {
                                options[i] = Marshal.PtrToStringAnsi(Marshal.ReadIntPtr(m_node.pEntries, i * 8));
                            }
                            m_propertyObject.AddProperty(displayName, displayName, desc, options[0], category, readOnly, options);
                            break;
                        }
                    case TUELEM_TYPE.TU_ElemCommand:
                        {
                            displayName = Marshal.PtrToStringAnsi(m_node.pDisplayName);
                            desc = Marshal.PtrToStringAnsi(m_node.pDesc);

                            string name = Marshal.PtrToStringAnsi(m_node.pName);
                            m_propertyObject.AddProperty(displayName, displayName, desc, m_node.uValue.t1.nVal, category, readOnly);
                            break;
                        }
                    default:break;
                }


                if (null == m_propertyObject)
                {
                    continue;
                }

                // timer
                if (m_node.PollingTime > 0)
                {
                    m_mapTimer.Add(displayName, displayName);
                }
                else
                {
                    if (TUELEM_TYPE.TU_ElemCategory != m_node.Type)
                    {
                        if (!m_mapUpdated.ContainsKey(displayName))
                        {
                            m_mapUpdated.Add(displayName, displayName);
                            //AttributeCollectionExtension.Add(DynTypeDescriptor.GetTypeDescriptor(m_propertyObject).GetProperties()[displayName].Attributes,
                            //    new BrowsableAttribute((int)m_node.Visibility <= m_visible? true : false));

                        }
                    }
                }
            }       
        }

        void UpdateTriggerValue(TUCAM_ELEMENT node)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            TUCAM_OPEN opCam = m_helperCamera.GetHandleParameter();

            TUCAM_VALUE_INFO valInfo;
            valInfo.nTextSize = 0;
            valInfo.nValue = 0;
            valInfo.pText = IntPtr.Zero;
            valInfo.nID = (int)TUCAM_IDINFO.TUIDI_BUS;

            if (TUCAMRET.TUCAMRET_SUCCESS != TUCamera.TUCAM_Dev_GetInfo(opCam.hIdxTUCam, ref valInfo) || GENICAM_INTERFACE != valInfo.nValue)
            {
                return;
            }

            if ( "TriggerMode" != Marshal.PtrToStringAnsi(node.pName) && "TriggerSource" != Marshal.PtrToStringAnsi(node.pName))
            {
                return;
            }

            m_triNode.pName = Marshal.StringToHGlobalAnsi("TriggerMode");
            TUCamera.TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, ref m_triNode, m_triNode.pName);
            TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref m_triNode);

            var data = Marshal.PtrToStringAnsi(IntPtr.Add(m_triNode.pEntries, (int)m_triNode.uValue.t1.nVal * 8));
            if (null == data)
            {
                return;
            }

            if (data == "On")
            {
                node.pName = Marshal.StringToHGlobalAnsi("TriggerSource");
                TUCamera.TUCAM_GenICam_ElementAttr(opCam.hIdxTUCam, ref node, node.pName);
                TUCamera.TUCAM_GenICam_GetElementValue(opCam.hIdxTUCam, ref node);

                data = Marshal.PtrToStringAnsi(IntPtr.Add(node.pEntries, (int)node.uValue.t1.nVal * 8));
                if (data == "Software")
                {
                    // Software trigger
                }
            }
            else
            {
                // turn off trigger
            }

        }

        void UpdateTimeStampValue(TUCAM_ELEMENT node)
        {
            if (null == m_helperCamera)
            {
                return;
            }

            if (Marshal.PtrToStringAnsi(node.pName) != "ImageStamping" && Marshal.PtrToStringAnsi(node.pName) != "TimeStamp")
            {
                return;
            }

            var data = Marshal.PtrToStringAnsi(IntPtr.Add(node.pEntries, (int)node.uValue.t1.nVal * 8));
            if (null == data)
            {
                return;
            }

            m_helperCamera.SetCapaValue((int)TUCAM_IDCAPA.TUIDC_ENABLETIMESTAMP, (data == "ON") ? 1 : 0);

        }

        void DeleteProperty()
        {

        }
    }
}
