/*
 * This class is Data block pool, used to store all data blocks that have been opened up for memory.
 *
 * Note: Each memory block has the same size.
 *
 * @author zhang ren
 */
#include "stdafx.h"
#include "DataBlockPool.h"

#include <algorithm>

namespace tu {
namespace utils {

DataBlockPool::DataBlockPool(size_t sizePerBlock)
        : m_sizePerBlock((sizePerBlock < 1 ? 1 : sizePerBlock))
        , m_blocks()
{

}

DataBlockPool::~DataBlockPool()
{
    m_blocks.clear();
}

/*
 * Declaration to add a single data block object
 * The memory size of the buffer created externally must be larger than the size passed in by the constructor
 * 
 * @param block Smart pointer to data block object passed in using right value reference
 *
 * @return DATA_BLOCK_ERROR
 */
DATA_BLOCK_ERROR DataBlockPool::announceBlock(DataBlockPtr &&block)
{
    size_t size = m_blocks.size();

    if (size >= MAX_POOL_SIZE)
    {
        return DB_ERR_OUT_OF_MEMORY;
    }

    if (block->isVaild() && block->getBufferSize() >= m_sizePerBlock)
    {
        m_blocks.emplace_back(std::move(block));
        return DB_ERR_SUCCESS;
    }

    return DB_ERR_INVALID_BUFFER;
}

/*
 * Declare the addition of a single data block object and the use of externally requested buffer memory
 * The memory size of the buffer created externally must be larger than the size passed in by the constructor
 * 
 * @param buffer The external address of the incoming data block buffer
 *
 * @return DATA_BLOCK_ERROR
 */
DATA_BLOCK_ERROR DataBlockPool::announceBlock(void *buffer)
{
    size_t size = m_blocks.size();

    if (size >= MAX_POOL_SIZE)
    {
        return DB_ERR_OUT_OF_MEMORY;
    }        

    auto block = std::make_unique<DataBlock>(size);

    if (DB_ERR_SUCCESS == block->announceBuffer(buffer, m_sizePerBlock))
    {
        m_blocks.emplace_back(std::move(block));
        return DB_ERR_SUCCESS;
    }

    return DB_ERR_INVALID_BUFFER;
}

/*
 * Declare the addition of a single data block object and request buffer memory
 *
 * @return DATA_BLOCK_ERROR
 */
DATA_BLOCK_ERROR DataBlockPool::allocAndAnnounceBlock()
{
    size_t size = m_blocks.size();

    if (size >= MAX_POOL_SIZE)
    {
        return DB_ERR_OUT_OF_MEMORY;
    }       

    auto block = std::make_unique<DataBlock>(size);

    if (DB_ERR_SUCCESS == block->allocAndAnnounceBuffer(m_sizePerBlock))
    {
        m_blocks.emplace_back(std::move(block));
        return DB_ERR_SUCCESS;
    }

    return DB_ERR_INVALID_BUFFER;
}

/*
 * Declare all data block objects and apply for buffer memory
 * 
 * @param nums The number of data block buffers
 *
 * @return DATA_BLOCK_ERROR
 */
DATA_BLOCK_ERROR DataBlockPool::allocAndAnnounceBlocks(size_t nums /*= MIN_POOL_SIZE*/)
{
    if (nums < MIN_POOL_SIZE || nums > MAX_POOL_SIZE)
    {
        return  DB_ERR_INVALID_PARAMETER;
    }        

    m_blocks.clear();

    // Create block buffer
    for (size_t i = 0; i < nums; ++i)
    {
        auto block = std::make_unique<DataBlock>(i);

        if (DB_ERR_SUCCESS == block->allocAndAnnounceBuffer(m_sizePerBlock))
        {
            m_blocks.emplace_back(std::move(block));
        }                
        else
        {
            break;
        }                
    }

    if (m_blocks.size() != static_cast<size_t>(nums))
    {
        m_blocks.clear();
        return DB_ERR_OUT_OF_MEMORY;
    }

    return DB_ERR_SUCCESS;
}

/*
 * Retrieve the corresponding data block pointer from the data block pool based on the index number
 * 
 * @param index Need to obtain the index number corresponding to the data block pointer in the pool
 *
 * @return DataBlock pointer
 */
DataBlock *DataBlockPool::getDataBlock(size_t index)
{
    if (m_blocks.empty() || index >= m_blocks.size())
    {
        return nullptr;
    }        

    return m_blocks.at(index).get();
}

/*
 * Retrieve the pointer to the last data block in the data block pool
 *
 * @return DataBlock pointer
 */
DataBlock *DataBlockPool::getBackDataBlock()
{
    if (m_blocks.empty())
    {
        return nullptr;
    }

    return m_blocks.back().get();
}

/*
 * Erase the pointer of a specific range of data blocks in the data block pool
 * Including elements pointed to by BeginPos, but not including elements pointed to by EndPos
 * 
 * @param beginPos Starting position of specified range
 * @param endPos   Ending position of the specified range
 *
 */
void DataBlockPool::eraseDataBlocks(int beginPos, int endPos)
{
    if (m_blocks.empty() || beginPos < endPos)
    {
        return;
    }

    auto beginIter = m_blocks.begin() + beginPos;
    auto endIter = m_blocks.begin() + endPos;

    m_blocks.erase(beginIter, endIter);
}

/*
 * Erase the specified block pointer in the block pool
 * If it is necessary to traverse and delete all data blocks, start from the last data block
 * 
 * @param block Specify the pointer of the data block
 *
 */
void DataBlockPool::eraseDataBlocks(DataBlock *block)
{
    // 1.Determine if it is the final element
    if (block == m_blocks.back().get())
    {
        m_blocks.pop_back();
        return;
    }

    // 2.Find the first element that meets the criteria
    auto it = std::find_if(m_blocks.begin(), m_blocks.end(), 
        [block](const DataBlockPtr &ptr) {
        return ptr.get() == block;
    });

    // 3.Delete the finded element
    if (it != m_blocks.end())
    {
        m_blocks.erase(it);
    }
}

}   // namespace utils
}   // namespace tu


