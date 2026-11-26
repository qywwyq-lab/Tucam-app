using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace GenICamAttribute
{
    public class DynamicClass
    {
        private dynamic dynamicProperties = new System.Dynamic.ExpandoObject();
        public void AddProperty(string propertyName, object propertyValue)
        {
            dynamicProperties[propertyName] = propertyValue;
            
        }
    }
}
