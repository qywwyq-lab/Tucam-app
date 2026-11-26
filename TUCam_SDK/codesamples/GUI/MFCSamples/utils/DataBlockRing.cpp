/*
 * This class is data block ring queue, used to process logically connected data blocks from beginning to end.
 *
 * @author zhang ren
 */
#include "stdafx.h"
#include "DataBlockRing.h"

#define DB_INFINITE 0xFFFFFFFFFFFFFFULL
 
namespace tu {
namespace utils {

DataBlockRing::DataBlockRing(size_t nums)
        : m_head(nullptr)
        , m_tail(nullptr)
        , m_queuedNums(0)
        , m_isAbort(false)
{
    initialize(nums);
}

DataBlockRing::~DataBlockRing()
{
    m_head = nullptr;
    m_tail = nullptr;

    m_nodes.clear();
}

void DataBlockRing::abort()
{
    m_isAbort = true;

    m_cvHead.notify_all();
    m_cvTail.notify_all();
}

bool DataBlockRing::resize(size_t nums)
{
    size_t size = m_nodes.size();

    if (nums == size)
    {
        return true;
    }     
    else if (nums > size)    // The new size is larger than the old size
    {
        for (size_t i = size; i < nums; ++i)
        {
            auto node = std::make_unique<DataBlockNode>(i);
            m_nodes.emplace_back(std::move(node));
        }

        // The queue before expansion is full, the head pointer must be pointed to the next node after expansion
        if (size == m_queuedNums)
        {
            m_head = m_nodes.at(m_queuedNums).get();
        }
    }
    else if (nums < size && m_queuedNums <= nums)   // The new size is smaller than the old size and the data in the queue is less than or equal to the new size
    { 
        for (size_t i = size; i > nums; --i)
        {
            m_nodes.pop_back();
        }
    }
    else 
    {
        return false;
    }

    connectedDataBlockNodes();

    return true;
}

bool DataBlockRing::isFull()
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);
    return (m_queuedNums >= m_nodes.size() ? true : false);
}

bool DataBlockRing::isEmpty()
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);
    return (m_queuedNums > 0 ? false : true);
}

size_t DataBlockRing::getFreeNums()
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);
    return (m_nodes.size() - m_queuedNums);
}

size_t DataBlockRing::getQueuedNums()
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);
    return m_queuedNums;
}

size_t DataBlockRing::getTotalNums()
{ 
    std::unique_lock<std::mutex> guard(m_mutexNodes);
    return m_nodes.size(); 
}

/*
 * Restore the initialization state of the data block ring.
 */
void DataBlockRing::reset()
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);

    m_queuedNums = 0;
    m_isAbort = false;

    if (m_nodes.size() >= MIN_RING_SIZE)
    {
        m_head = m_nodes.at(0).get();
        m_tail = m_nodes.at(0).get();
    }  
}

/*
 * Push into the queue operation.
 * When the queue is full, the blocking function waits for a signal.
 * 
 * @param block Pointer to the data block that needs to be push into the queue
 *
 */
void DataBlockRing::enqueue(DataBlock *block)
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);

    // When the queue is full, wait for a free position in the queue before performing the join operation
    // (waiting for the data block to exit the queue may affect the acquisition of the next data block at the bottom level)
    m_cvHead.wait(guard, [&]() { return (m_isAbort || m_queuedNums < m_nodes.size()); });

    // Push into the queue operation, the header data block pointer points to the next data block
    m_head->setDataBlock(block);
    m_head = m_head->getNextBlock();

    // Add one block object into the queue
    ++m_queuedNums;

    // Before notification, manually unlock to prevent waiting threads from being immediately blocked after being awakened
    guard.unlock();

    // Wake up the queue thread
    m_cvTail.notify_all();
}

/*
 * Push into the queue operation.
 * When the queue is full, the function is not blocked and the return value is failure.
 * 
 * @param block Pointer to the data block that needs to be push into the queue
 *
 * @return success or failure
 */
bool DataBlockRing::tryEnqueue(DataBlock *block)
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);

    if (m_queuedNums < m_nodes.size())
    {
        // Push into the queue operation, the header data block pointer points to the next data block
        m_head->setDataBlock(block);
        m_head = m_head->getNextBlock();

        // Counter up by one
        ++m_queuedNums;

        // Before notification, manually unlock to prevent waiting threads from being immediately blocked after being awakened
        guard.unlock();

        // Wake up the queue thread
        m_cvTail.notify_all();

        return true;
    }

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
DataBlock *DataBlockRing::dequeue(DATA_BLOCK_ERROR &err)
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);
/*
    // When the queue is empty, do not wake up (to avoid false wake-up, a judgment needs to be made after waking up)
    while (m_queuedNums < 1)
    {
        m_cvTail.wait(guard);
    }
*/
    m_cvTail.wait(guard, [&]() { return (m_isAbort || m_queuedNums > 0); });

    // Abort and quit
    if (m_isAbort)
    {
        err = DB_ERR_ABORT;
        return nullptr;
    }

    auto tail = m_tail->getDataBlock();

    // Pop out queue operation, the tail data block pointer points to the next data block
    m_tail->setDataBlock(nullptr);
    m_tail = m_tail->getNextBlock();

    // Counter decrease by one 
    --m_queuedNums;

    // Wake up the joining queue thread
    m_cvHead.notify_all();

    err = DB_ERR_SUCCESS;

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
DataBlock *DataBlockRing::dequeue(uint64_t timeout, DATA_BLOCK_ERROR &err)
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);

    // std::chrono::milliseconds The maximum range is long long, and the sign bit occupies one bit
    // Maximum value 0xFFFFFFFFFFFFFFFULL
    if (timeout > DB_INFINITE)
    {
        timeout = DB_INFINITE;
    }
   
    std::chrono::milliseconds duration(timeout);
    m_cvTail.wait_for(guard, duration, [&]() { return (m_isAbort || m_queuedNums > 0); });

    // Abort and quit
    if (m_isAbort)
    {
        err = DB_ERR_ABORT;
        return nullptr;
    }

    // Timeout and quit
    if (0 == m_queuedNums)
    {
        err = DB_ERR_TIMEOUT;
        return nullptr;
    }

    auto tail = m_tail->getDataBlock();

    // Pop out queue operation, the tail data block pointer points to the next data block
    m_tail->setDataBlock(nullptr);
    m_tail = m_tail->getNextBlock();

    // Counter decrease by one 
    --m_queuedNums;

    // Wake up the joining queue thread
    m_cvHead.notify_all();

    err = DB_ERR_SUCCESS;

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
DataBlock *DataBlockRing::tryDequeue(DATA_BLOCK_ERROR &err)
{
    std::unique_lock<std::mutex> guard(m_mutexNodes);

    if (0 == m_queuedNums)
    {
        err = DB_ERR_INVALID_VALUE;
        return nullptr;
    }

    auto tail = m_tail->getDataBlock();

    // Pop out queue operation, the tail data block pointer points to the next data block
    m_tail->setDataBlock(nullptr);
    m_tail = m_tail->getNextBlock();

    // Counter decrease by one 
    --m_queuedNums;

    // Wake up the joining queue thread
    m_cvHead.notify_all();

    err = DB_ERR_SUCCESS;

    return tail;
}

void DataBlockRing::initialize(size_t nums /*= 1*/)
{
    for (size_t i = 0; i < nums; ++i)
    {
        auto node = std::make_unique<DataBlockNode>(i);
        m_nodes.emplace_back(std::move(node));
    }

    m_head = m_nodes.at(0).get();
    m_tail = m_nodes.at(0).get();

    connectedDataBlockNodes();
}

/*
 * Connect the data block nodes at the beginning and end to form a data block ring.
 * After declaring all data blocks, call this interface.
 */
void DataBlockRing::connectedDataBlockNodes()
{
    auto size = static_cast<size_t>(m_nodes.size() - 1);

    if (size < 0)
    {
        return;
    }

    m_nodes.at(0)->setPrevBlock(m_nodes.at(size).get());
    m_nodes.at(size)->setNextBlock(m_nodes.at(0).get());    

    for (size_t i = 0; i < size; ++i)
    {
        m_nodes.at(i)->setNextBlock(m_nodes.at(i + 1).get());
        m_nodes.at(size - i)->setPrevBlock(m_nodes.at(size - i - 1).get());
    }
}


}   // namespace utils
}   // namespace tu


