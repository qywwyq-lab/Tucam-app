/*
 * This class is data block pool, used to store all data blocks that have been opened up for memory.
 *
 * Note: Each memory block has the same size.
 *
 * @author zhang ren
 */
#ifndef _DATA_BLOCK_POOL_H_
#define _DATA_BLOCK_POOL_H_

#include <mutex>

#include "DataBlock.hpp"

namespace tu {
namespace utils {

#define MIN_POOL_SIZE 1
#define MAX_POOL_SIZE 0xFFFFFFFF

class DataBlockPool
{   
public:
    explicit DataBlockPool(size_t sizePerBlock);
    virtual ~DataBlockPool();

    DataBlockPool(const DataBlockPool &pool) = delete;
    DataBlockPool &operator= (const DataBlockPool &pool) = delete;


    DATA_BLOCK_ERROR announceBlock(DataBlockPtr &&block);
    DATA_BLOCK_ERROR announceBlock(void *buffer);

    DATA_BLOCK_ERROR allocAndAnnounceBlock();
    DATA_BLOCK_ERROR allocAndAnnounceBlocks(size_t nums = MIN_POOL_SIZE);


    DataBlock *getDataBlock(size_t index);
    DataBlock *getBackDataBlock();

    void eraseDataBlocks(int beginPos, int endPos);
    void eraseDataBlocks(DataBlock *block);

    inline void popBack() { m_blocks.pop_back(); }

    inline void clear() { m_blocks.clear(); }
    inline size_t getNumBlocks() { return m_blocks.size(); }
    inline size_t getDataBufferSize() const { return m_sizePerBlock; }

    inline DataBlock *getDataBlockNoCheck(size_t index) { return m_blocks.at(index).get(); }

    inline void setDataBufferSize(size_t sizePerBlock) { m_sizePerBlock = (sizePerBlock < 1 ? 1 : sizePerBlock); }
 
protected:

    size_t m_sizePerBlock;      // The size of each data block buffer

    DataBlockPtrs m_blocks;     // Data Block List
};

using DataBlockPoolPtr = std::unique_ptr<DataBlockPool>;
using DataBlockPoolPtrs = std::vector<DataBlockPoolPtr>;
  
}   // namespace utils
}   // namespace tu

#endif  // _DATA_BLOCK_POOL_H_

