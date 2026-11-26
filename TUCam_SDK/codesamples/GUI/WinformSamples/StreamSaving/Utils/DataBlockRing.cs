using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;

namespace StreamSaving.Utils
{
    class DataBlockRing
    {

        static uint MIN_RING_SIZE = 1;
        static uint MAX_RING_SIZE = 0xFFFFFFFF;
        DataBlockNode m_head;              // Pointer to the header data block
        DataBlockNode m_tail;              // Pointer to the tail data block

        int m_queuedNums;                  // The number of blocks in the queue
        Mutex m_mutexNodes = new Mutex();                // Data block node list mutex lock

        List<DataBlockNode> m_nodes;           // Data block node list

        bool m_isAbort;                     // Termination condition variable


        Semaphore m_cvHead = new Semaphore(0, 100);                 // Head data block pointer conditional variable
        Semaphore m_cvTail = new Semaphore(0, 100);                 // Tail data block pointer conditional variable

        public DataBlockRing(int nums)
        {
            m_head = null;
            m_tail = null;
            m_queuedNums = 0;
            m_isAbort = false;

            initialize(nums);
        }

        public void initialize(int nums = 1)
        {
            m_nodes = new List<DataBlockNode>();
            for (int i = 0; i < nums; ++i)
            {
                DataBlockNode block = new DataBlockNode(i);
                m_nodes.Add(block);
            }

            m_head = m_nodes.ElementAt(0);
            m_tail = m_nodes.ElementAt(0);

            connectedDataBlockNodes();
        }

        /*
         * Connect the data block nodes at the beginning and end to form a data block ring.
         * After declaring all data blocks, call this interface.
         */
        public void connectedDataBlockNodes()
        {
            int size = m_nodes.Count() - 1;

            if (size < 0)
            {
                return;
            }

            m_nodes.ElementAt(0).setPrevBlock(m_nodes.Last());
            m_nodes.Last().setNextBlock(m_nodes.ElementAt(0));

            for (int i = 0; i < size; ++i)
            {
                m_nodes.ElementAt(i).setNextBlock(m_nodes.ElementAt(i+1));
                m_nodes.ElementAt(size - i).setPrevBlock(m_nodes.ElementAt(size - i -1));
            }

        }

        public void abort()
        {
            m_isAbort = true;

            m_cvHead.Release();
            m_cvTail.Release();
        }

        public bool resize(int nums)
        {
            int size = m_nodes.Count();

            if (nums == size)
            {
                return true;
            }
            else if (nums > size)    // The new size is larger than the old size
            {
                for (int i = size; i < nums; ++i)
                {
                    var node = new DataBlockNode(i);
                    m_nodes.Add(node);
                }

                // The queue before expansion is full, the head pointer must be pointed to the next node after expansion
                if (size == m_queuedNums)
                {
                    m_head = m_nodes.ElementAt(m_queuedNums);
                }
            }
            else if (nums < size && m_queuedNums <= nums)   // The new size is smaller than the old size and the data in the queue is less than or equal to the new size
            {
                for (int i = size; i > nums; --i)
                {
                    m_nodes.Remove(m_nodes.Last());
                }
            }
            else
            {
                return false;
            }

            connectedDataBlockNodes();

            return true;

        }

        public bool isFull()
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);
            m_mutexNodes.WaitOne();
            bool ret = (m_queuedNums >= m_nodes.Count() ? true : false);
            m_mutexNodes.ReleaseMutex();
            return ret;
        }

        public bool isEmpty()
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);
            m_mutexNodes.WaitOne();
            bool ret = (m_queuedNums > 0 ? false : true);
            m_mutexNodes.ReleaseMutex();
            return ret;
        }

        public int getFreeNums()
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);
            m_mutexNodes.WaitOne();
            int ret = (m_nodes.Count() - m_queuedNums);
            m_mutexNodes.ReleaseMutex();
            return ret;
        }

        public int getTotalNums()
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);
            m_mutexNodes.WaitOne();
            int ret = m_nodes.Count();
            m_mutexNodes.ReleaseMutex();
            return ret;
        }

        public int getQueuedNums()
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);
            m_mutexNodes.WaitOne();
            int ret = m_queuedNums;
            m_mutexNodes.ReleaseMutex();
            return ret;
        }

        /*
         * Restore the initialization state of the data block ring.
         */
        public void reset()
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);
            m_mutexNodes.WaitOne();

            m_queuedNums = 0;
            m_isAbort = false;

            if (m_nodes.Count() >= MIN_RING_SIZE)
            {
                m_head = m_nodes.ElementAt(0);
                m_tail = m_nodes.ElementAt(0);
            }
            m_mutexNodes.ReleaseMutex();

        }

        /*
         * Push into the queue operation.
         * When the queue is full, the blocking function waits for a signal.
         * 
         * @param block Pointer to the data block that needs to be push into the queue
         *
         */
        public void enqueue(DataBlock block)
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);
            m_mutexNodes.WaitOne();
            // When the queue is full, wait for a free position in the queue before performing the join operation
            // (waiting for the data block to exit the queue may affect the acquisition of the next data block at the bottom level)
            //m_cvHead.wait(guard, [&]() { return (m_isAbort || m_queuedNums < m_nodes.Count()); });
            m_cvHead.WaitOne(100, m_isAbort || m_queuedNums < m_nodes.Count());

            // Push into the queue operation, the header data block pointer points to the next data block
            m_head.setDataBlock(block);
            m_head = m_head.getNextBlock();

            // Add one block object into the queue
            ++m_queuedNums;

            // Before notification, manually unlock to prevent waiting threads from being immediately blocked after being awakened
            m_mutexNodes.ReleaseMutex();

            // Wake up the queue thread
            //m_cvTail.notify_all();
            m_cvTail.Release();
        }

        /*
         * Push into the queue operation.
         * When the queue is full, the function is not blocked and the return value is failure.
         * 
         * @param block Pointer to the data block that needs to be push into the queue
         *
         * @return success or failure
         */
        public bool tryEnqueue(DataBlock block)
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);

            m_mutexNodes.WaitOne();
            if (m_queuedNums < m_nodes.Count())
            {
                // Push into the queue operation, the header data block pointer points to the next data block
                m_head.setDataBlock(block);
                m_head = m_head.getNextBlock();

                // Counter up by one
                ++m_queuedNums;

                // Before notification, manually unlock to prevent waiting threads from being immediately blocked after being awakened
                m_mutexNodes.ReleaseMutex();

                // Wake up the queue thread
                m_cvTail.Release();

                return true;
            }
            m_mutexNodes.ReleaseMutex();


            return false;

        }

        /*
         * Pop out of the queue operation.
         * When the queue is empty, the blocking function waits for a signal.
         * 
         * @param err Return the function execution result
         *
         * @return Pointer to data block
         */
        public DataBlock dequeue(ref DATA_BLOCK_ERROR err)
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);
            /*
                // When the queue is empty, do not wake up (to avoid false wake-up, a judgment needs to be made after waking up)
                while (m_queuedNums < 1)
                {
                    m_cvTail.wait(guard);
                }
            */
            //m_cvTail.wait(guard, [&]() { return (m_isAbort || m_queuedNums > 0); });
            m_cvTail.WaitOne(100, (m_isAbort || m_queuedNums > 0));

            // Abort and quit
            if (m_isAbort)
            {
                err = DATA_BLOCK_ERROR.DB_ERR_ABORT;
                return null;
            }

            var tail = m_tail.getDataBlock();

            // Pop out queue operation, the tail data block pointer points to the next data block
            m_tail.setDataBlock(null);
            m_tail = m_tail.getNextBlock();

            // Counter decrease by one 
            --m_queuedNums;

            // Wake up the joining queue thread
            //m_cvHead.notify_all();
            m_cvHead.Release();

            err = DATA_BLOCK_ERROR.DB_ERR_SUCCESS;

            return tail;

        }

        /*
         * Pop out of the queue operation.
         * When the queue is empty, the blocking function waits for a signal and returns a timeout.
         * 
         * @param timeout Timeout, in milliseconds
         * @param err     Return the function execution result
         *
         * @return Pointer to data block
         */
        public DataBlock dequeue(UInt64 timeout, ref DATA_BLOCK_ERROR err)
        {
            //std::unique_lock<std::mutex> guard(m_mutexNodes);

            // std::chrono::milliseconds The maximum range is long long, and the sign bit occupies one bit
            // Maximum value 0xFFFFFFFFFFFFFFFULL
            if (timeout > 0xFFFFFFFFFFFFF)
            {
                timeout = 0xFFFFFFFFFFFFF;
            }

            //std::chrono::milliseconds duration(timeout);
            //m_cvTail.wait_for(guard, duration, [&]() { return (m_isAbort || m_queuedNums > 0); });
            m_cvTail.WaitOne((int)timeout, (m_isAbort || m_queuedNums > 0));

            // Abort and quit
            if (m_isAbort)
            {
                err = DATA_BLOCK_ERROR.DB_ERR_ABORT;
                return null;
            }

            // Timeout and quit
            if (0 == m_queuedNums)
            {
                err = DATA_BLOCK_ERROR.DB_ERR_TIMEOUT;
                return null;
            }

            var tail = m_tail.getDataBlock();

            // Pop out queue operation, the tail data block pointer points to the next data block
            m_tail.setDataBlock(null);
            m_tail = m_tail.getNextBlock();

            // Counter decrease by one 
            --m_queuedNums;

            // Wake up the joining queue thread
            //m_cvHead.notify_all();
            m_cvHead.Release();

            err = DATA_BLOCK_ERROR.DB_ERR_SUCCESS;

            return tail;

        }

        /*
         * Pop out of the queue operation.
         * When the queue is empty, the function is not blocked and the return value is a null pointer.
         * 
         * @param err Return the function execution result
         *
         * @return Pointer to data block
         */
        public DataBlock tryDequeue(ref DATA_BLOCK_ERROR err)
        {

            //std::unique_lock<std::mutex> guard(m_mutexNodes);
            m_mutexNodes.WaitOne();
            if (0 == m_queuedNums)
            {
                err = DATA_BLOCK_ERROR.DB_ERR_INVALID_VALUE;
                m_mutexNodes.ReleaseMutex();

                return null;
            }

            var tail = m_tail.getDataBlock();

            // Pop out queue operation, the tail data block pointer points to the next data block
            m_tail.setDataBlock(null);
            m_tail = m_tail.getNextBlock();

            // Counter decrease by one 
            --m_queuedNums;

            // Wake up the joining queue thread
            //m_cvHead.notify_all();
            m_cvHead.Release();

            err = DATA_BLOCK_ERROR.DB_ERR_SUCCESS;
            m_mutexNodes.ReleaseMutex();

            return tail;

        }


    }
}
