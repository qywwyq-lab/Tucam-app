using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace StreamSaving.Utils
{
    public enum DATA_BLOCK_ERROR
    {
        DB_ERR_SUCCESS = 0,
        DB_ERR_ERROR = -1001,
        DB_ERR_INVALID_PARAMETER = -1009,
        DB_ERR_TIMEOUT = -1011,   /* GenTL v1.1 */
        DB_ERR_ABORT = -1012,   /* GenTL v1.1 */
        DB_ERR_INVALID_BUFFER = -1013,   /* GenTL v1.1 */
        DB_ERR_BUFFER_TOO_SMALL = -1016,   /* GenTL v1.4 */
        DB_ERR_INVALID_INDEX = -1017,   /* GenTL v1.4 */
        DB_ERR_INVALID_VALUE = -1019,   /* GenTL v1.4 */
        DB_ERR_OUT_OF_MEMORY = -1021,   /* GenTL v1.4 */
        DB_ERR_BUSY = -1022,   /* GenTL v1.5 */
    }

    public class DataBlock
    {
        int m_id;                   // Data Block ID
        int m_bufferSize;           // The size of the data block buffer

        bool m_isBusy;              // Is the data block in a busy state

        public IntPtr m_data;       // Raw pointer of data block
        public IntPtr m_buffer;     // Smart pointer for data block buffer

        public DataBlock(int id = 0)
        {
            m_id = id;
            m_bufferSize = 0;
            m_isBusy = false;
            m_data = IntPtr.Zero;
            m_buffer = IntPtr.Zero;
        }

        public DATA_BLOCK_ERROR clear()
        {
            if (m_isBusy)
            {
                return DATA_BLOCK_ERROR.DB_ERR_BUSY;
            }

            if (IntPtr.Zero == m_data)
            {
                return DATA_BLOCK_ERROR.DB_ERR_INVALID_BUFFER;
            }

            //memset(m_data, 0, m_bufferSize);
            return DATA_BLOCK_ERROR.DB_ERR_SUCCESS;
        }

        public DATA_BLOCK_ERROR announceBuffer(IntPtr buffer, int size)
        {
            if (m_isBusy)
            {
                return DATA_BLOCK_ERROR.DB_ERR_BUSY;
            }

            if (IntPtr.Zero == buffer || size < 1)
            {
                return DATA_BLOCK_ERROR.DB_ERR_INVALID_PARAMETER;
            }

            m_data = buffer;
            m_bufferSize = size;

            return clear();
        }

        public DATA_BLOCK_ERROR allocAndAnnounceBuffer(int size)
        {
            if (m_isBusy)
            {
                return DATA_BLOCK_ERROR.DB_ERR_BUSY;
            }

            if (size < 1)
            {
                return DATA_BLOCK_ERROR.DB_ERR_INVALID_PARAMETER;
            }

            if (IntPtr.Zero == m_buffer || m_bufferSize < size)
            {
                try
                {
                    m_buffer = Marshal.AllocHGlobal(size);
                    m_bufferSize = size;
                }
                catch (Exception e)
            {
                    m_buffer = IntPtr.Zero;
                }
                }

                if (IntPtr.Zero == m_buffer)
                {
                    return DATA_BLOCK_ERROR.DB_ERR_INVALID_BUFFER;
                }

                m_data = m_buffer;

                return clear();
            }

        public int getID() { return m_id; }
        public IntPtr getDataPtr() { return m_data; }
        public bool isVaild() { return (IntPtr.Zero == m_data)? false : true; }
        public int getBufferSize() { return m_bufferSize; }

        public bool isBusy() { return m_isBusy; }
        public void setBusyState(bool isBusy = false) { m_isBusy = isBusy; }

        }
}
