/*
 * This class is data block ring queue, used to process logically connected data blocks from beginning to end.
 *
 * @author zhang ren
 */
#ifndef _DATA_BLOCK_RING_H_
#define _DATA_BLOCK_RING_H_

#include <mutex>

#include "DataBlockNode.hpp"

namespace tu {
namespace utils {

#define MIN_RING_SIZE 1
#define MAX_RING_SIZE 0xFFFFFFFF

class DataBlockRing
{   
public:
    explicit DataBlockRing(size_t nums);
    virtual ~DataBlockRing();

    DataBlockRing(const DataBlockRing &ring) = delete;
    DataBlockRing &operator= (const DataBlockRing &ring) = delete;

    void abort();
    bool resize(size_t nums);
    bool isFull();
    bool isEmpty();
    size_t getFreeNums();
    size_t getTotalNums();
    size_t getQueuedNums();
 
    void reset();

    void enqueue(DataBlock *block);
    bool tryEnqueue(DataBlock *block);

    DataBlock *dequeue(DATA_BLOCK_ERROR &err);
    DataBlock *dequeue(uint64_t timeout, DATA_BLOCK_ERROR &err);

    DataBlock *tryDequeue(DATA_BLOCK_ERROR &err);

protected:

    void initialize(size_t nums = 1);

    void connectedDataBlockNodes();

    DataBlockNode *m_head;              // Pointer to the header data block
    DataBlockNode *m_tail;              // Pointer to the tail data block
  
    size_t m_queuedNums;                // The number of blocks in the queue
    std::mutex m_mutexNodes;            // Data block node list mutex lock
    
    DataBlockNodePtrs m_nodes;          // Data block node list

    bool m_isAbort;                     // Termination condition variable
    std::condition_variable m_cvHead;   // Head data block pointer conditional variable
    std::condition_variable m_cvTail;   // Tail data block pointer conditional variable
};

using DataBlockRingPtr = std::unique_ptr<DataBlockRing>;
using DataBlockRingPtrs = std::vector<DataBlockRingPtr>;
  
}   // namespace utils
}   // namespace tu

#endif  // _DATA_BLOCK_RING_H_

