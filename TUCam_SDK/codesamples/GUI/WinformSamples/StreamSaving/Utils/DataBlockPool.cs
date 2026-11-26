using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace StreamSaving.Utils
{
    class DataBlockPool
    {
        public static int MIN_POOL_SIZE = 1;
        public static uint MAX_POOL_SIZE = 0xFFFFFFFF;
        int m_sizePerBlock;                                 // The size of each data block buffer
        List<DataBlock> m_blocks = new List<DataBlock>();     // Data Block List

        public DataBlockPool(int sizePerBlock)
        {
            m_sizePerBlock = sizePerBlock < 1 ? 1 : sizePerBlock;
        }

        /*
         * Declaration to add a single data block object
         * The memory size of the buffer created externally must be larger than the size passed in by the constructor
         * 
         * @param block Smart pointer to data block object passed in using right value reference
         *
         * @return DATA_BLOCK_ERROR
         */
        public DATA_BLOCK_ERROR announceBlock(DataBlock block)
        {
            int size = m_blocks.Count();

            if (size >= MAX_POOL_SIZE)
            {
                return DATA_BLOCK_ERROR.DB_ERR_OUT_OF_MEMORY;
            }

            if (block.isVaild() && block.getBufferSize() >= m_sizePerBlock)
            {
                m_blocks.Add(block);
                return DATA_BLOCK_ERROR.DB_ERR_SUCCESS;
            }

            return DATA_BLOCK_ERROR.DB_ERR_INVALID_BUFFER;
        }

        /*
        * Declare the addition of a single data block object and the use of externally requested buffer memory
        * The memory size of the buffer created externally must be larger than the size passed in by the constructor
        * 
        * @param buffer The external address of the incoming data block buffer
        *
        * @return DATA_BLOCK_ERROR
        */
        public DATA_BLOCK_ERROR announceBlock(IntPtr buffer)
        {
            int size = m_blocks.Count();

            if (size >= MAX_POOL_SIZE)
            {
                return DATA_BLOCK_ERROR.DB_ERR_OUT_OF_MEMORY;
            }

            DataBlock dataBlock = new DataBlock(size);

            if (DATA_BLOCK_ERROR.DB_ERR_SUCCESS == dataBlock.announceBuffer(buffer, m_sizePerBlock))
            {
                m_blocks.Add(dataBlock);
                return DATA_BLOCK_ERROR.DB_ERR_SUCCESS;
            }

            return DATA_BLOCK_ERROR.DB_ERR_INVALID_BUFFER;
        }

        /*
         * Declare the addition of a single data block object and request buffer memory
         *
         * @return DATA_BLOCK_ERROR
         */
        public DATA_BLOCK_ERROR allocAndAnnounceBlock()
        {
            int size = m_blocks.Count();

            if (size >= MAX_POOL_SIZE)
            {
                return DATA_BLOCK_ERROR.DB_ERR_OUT_OF_MEMORY;
            }

            DataBlock block = new DataBlock(size);

            if (DATA_BLOCK_ERROR.DB_ERR_SUCCESS == block.allocAndAnnounceBuffer(m_sizePerBlock))
            {
                m_blocks.Add(block);
                return DATA_BLOCK_ERROR.DB_ERR_SUCCESS;
            }

            return DATA_BLOCK_ERROR.DB_ERR_INVALID_BUFFER;

        }

        /*
         * Declare all data block objects and apply for buffer memory
         * 
         * @param nums The number of data block buffers
         *
         * @return DATA_BLOCK_ERROR
         */
        public DATA_BLOCK_ERROR allocAndAnnounceBlocks(int nums = 1)
        {
            if (nums < MIN_POOL_SIZE || nums > MAX_POOL_SIZE)
            {
                return DATA_BLOCK_ERROR.DB_ERR_INVALID_PARAMETER;
            }

            m_blocks.Clear();

            // Create block buffer
            for (int i = 0; i < nums; ++i)
            {
                DataBlock block = new DataBlock(i);

                if (DATA_BLOCK_ERROR.DB_ERR_SUCCESS == block.allocAndAnnounceBuffer(m_sizePerBlock))
                {
                    m_blocks.Add(block);
                }
                else
                {
                    break;
                }
            }

            if (m_blocks.Count() != nums)
            {
                m_blocks.Clear();
                return DATA_BLOCK_ERROR.DB_ERR_OUT_OF_MEMORY;
            }

            return DATA_BLOCK_ERROR.DB_ERR_SUCCESS;
        }

        /*
         * Retrieve the corresponding data block pointer from the data block pool based on the index number
         * 
         * @param index Need to obtain the index number corresponding to the data block pointer in the pool
         *
         * @return DataBlock pointer
         */
        public DataBlock getDataBlock(int index)
        {
            if (m_blocks.Count == 0 || index >= m_blocks.Count())
            {
                return null;
            }

            return m_blocks.ElementAt(index);
        }

        /*
         * Retrieve the pointer to the last data block in the data block pool
         *
         * @return DataBlock pointer
         */
        public DataBlock getBackDataBlock()
        {
            if (m_blocks.Count() == 0)
            {
                return null;
            }

            return m_blocks.Last();
        }

        /*
         * Erase the pointer of a specific range of data blocks in the data block pool
         * Including elements pointed to by BeginPos, but not including elements pointed to by EndPos
         * 
         * @param beginPos Starting position of specified range
         * @param endPos   Ending position of the specified range
         *
         */
        public void eraseDataBlocks(int beginPos, int endPos)
        {
            if (m_blocks.Count() == 0 || beginPos < endPos)
            {
                return;
            }

            m_blocks.RemoveRange(beginPos, endPos);
        }

        /*
         * Erase the specified block pointer in the block pool
         * If it is necessary to traverse and delete all data blocks, start from the last data block
         * 
         * @param block Specify the pointer of the data block
         *
         */
        public void eraseDataBlocks(DataBlock block)
        {
            // 1.Determine if it is the final element
            if (block == m_blocks.Last())
            {
                m_blocks.Remove(block);
                return;
            }

            // 2.Find the first element that meets the criteria

            List<DataBlock> result = m_blocks.FindAll((s) => { return s == block; });

            // 3.Delete the finded element
            if (result.Count() != 0)
            {
                //m_blocks.erase(it);
                m_blocks.Remove(result.First());
            }
        }

        public void popBack() { //m_blocks.pop_back();
                         //
                         }

        public void clear() { m_blocks.Clear(); }

        public int getNumBlocks() { return m_blocks.Count(); }

        public int getDataBufferSize()  { return m_sizePerBlock; }

        public DataBlock getDataBlockNoCheck(int index) { return m_blocks.ElementAt(index); }

        public void setDataBufferSize(int sizePerBlock) { m_sizePerBlock = (sizePerBlock < 1 ? 1 : sizePerBlock); }
}
}
