using StreamSaving.Utils;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace StreamSaving.Module
{
    public class HelperQueue
    {
        IntPtr m_data;                   // Raw pointer of data block
        UInt64 m_bufferSize;            // The size of the data block buffer
        IntPtr m_buffer;         // Smart pointer for data block buffer

        DataBlockPool m_blockPool;   // The data blocks pool
        DataBlockRing m_queueInput;  // Input buffer queue
        DataBlockRing m_queueOutput; // Output buffer queue

        public HelperQueue()
        {
            m_data = IntPtr.Zero;
            m_buffer = IntPtr.Zero;
            m_bufferSize = 0;
            m_queueInput = null;
            m_queueOutput = null;
        }

        public bool AllocBuffer(int frameBytes, int framesNum)
        {
            HelperRam ram = new HelperRam();
            int framesMax = (int)ram.GetToBeSavedFramesMax((ulong)frameBytes);

            // There is not enough memory to alloc
            if (framesMax < framesNum)
            {
                return false;
            }

            int bufferSize = frameBytes * framesNum;

            try
            {
                m_buffer = Marshal.AllocHGlobal(bufferSize);
            }
            catch (Exception e)
    {
                m_buffer = IntPtr.Zero;
            }

            if (IntPtr.Zero == m_buffer)
            {
                return false;
            }

            m_data = m_buffer;
            m_bufferSize = (ulong)bufferSize;

            return true;

            }

        public bool AllocBlockPool(int frameBytes, int framesNum)
        {
            if (IntPtr.Zero == m_data || 0 == m_bufferSize)
            {
                return false;
            }

            //auto data = static_cast < unsigned char*> (m_data);
            IntPtr data = m_data;
            m_blockPool = new DataBlockPool(frameBytes);

            for (int i = 0; i < framesNum; ++i)
            {
                m_blockPool.announceBlock(data);

                data += frameBytes;
            }

            return true;

        }

        public bool AllocQueueInput()
        {
            if (null == m_blockPool || m_blockPool.getNumBlocks() < 1)
            {
                return false;
            }

            m_queueInput = new DataBlockRing(m_blockPool.getNumBlocks());
            return true;

        }

        public bool AllocQueueOutput()
        {
            if (null == m_blockPool || m_blockPool.getNumBlocks() < 1)
            {
                return false;
            }

            m_queueOutput = new DataBlockRing(m_blockPool.getNumBlocks());
            return true;
        }

        public void AcqQueueAllToInput()
        {
            if (null == m_queueInput || null == m_queueOutput)
            {
                return;
            }

            // Restore the queue status first
            m_queueInput.reset();
            m_queueOutput.reset();

            var size = m_blockPool.getNumBlocks();

            for (int i = 0; i < size; ++i)
            {
                DataBlock block = m_blockPool.getDataBlockNoCheck(i);
                m_queueInput.enqueue(block);
            }
        }

        public void ResetQueue()
        {
            if (null != m_queueInput)
            {
                m_queueInput.reset();
            }

            if (null != m_queueOutput)
            {
                m_queueOutput.reset();
            }

            AcqQueueAllToInput();
        }

        public void AbortQueue()
        {
            if (null != m_queueInput)
            {
                m_queueInput.abort();
            }

            if (null != m_queueOutput)
            {
                m_queueOutput.abort();
            }
        }

        public DataBlock GetBlockFromQueueOutput()
        {
            if (null == m_queueOutput)
            {
                return null;
            }

            // Dequeue the first block
            DATA_BLOCK_ERROR err = DATA_BLOCK_ERROR.DB_ERR_SUCCESS;
            var block = m_queueOutput.dequeue(ref err);

            return block;
        }

        public void DeliveryBlockToQueueInput(DataBlock block)
        {
            if (null != m_queueInput)
            {
                m_queueInput.enqueue(block);
            }
        }

        public void DeliveryBlockToQueueOutput(DataBlock block)
        {
            if (null != m_queueOutput)
            {
                m_queueOutput.enqueue(block);
            }
        }

        public void RevokeBuffer()
        {
            m_blockPool = null;
            m_queueInput = null;
            m_queueOutput = null;

            m_data = IntPtr.Zero;
            m_buffer = IntPtr.Zero;

            m_bufferSize = 0;
        }

        public bool AllocAndAnnounceBuffer(int frameBytes, int framesNum)
        {
            bool ret = false;

            do
            {
                ret = AllocBuffer(frameBytes, framesNum);
                if (!ret)
                {
                    break;
                }

                ret = AllocBlockPool(frameBytes, framesNum);
                if (!ret)
                {
                    break;
                }

                AllocQueueInput();
                AllocQueueOutput();
                AcqQueueAllToInput();

            } while (false);

            if (!ret)
            {
                RevokeBuffer();
                return false;
            }

            return true;
        }

        public DataBlock GetBlockFromQueueInput()
        {
            if (null == m_queueInput)
            {
                return null;
            }

            // Dequeue the first block
            DATA_BLOCK_ERROR err = DATA_BLOCK_ERROR.DB_ERR_SUCCESS;
            var block = m_queueInput.tryDequeue(ref err);

            return block;
        }
    }
}
