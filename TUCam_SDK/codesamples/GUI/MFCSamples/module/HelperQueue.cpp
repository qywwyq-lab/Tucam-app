#include "stdafx.h"
#include "HelperQueue.h"
#include "HelperRam.h"

CHelperQueue::CHelperQueue()
    : m_data(nullptr)
    , m_buffer(nullptr)
    , m_bufferSize(0)
    , m_queueInput(nullptr)
    , m_queueOutput(nullptr)
{

}

CHelperQueue::~CHelperQueue()
{
    RevokeBuffer();
}

bool CHelperQueue::AllocAndAnnounceBuffer(int frameBytes, int framesNum)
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

    } while (0);

    if (!ret)
    {
        RevokeBuffer();
        return false;
    }

    return true;
}

DataBlock *CHelperQueue::GetBlockFromQueueInput()
{
    if (nullptr == m_queueInput)
    {
        return nullptr;
    }

    // Dequeue the first block
    DATA_BLOCK_ERROR err;
    auto block = m_queueInput->tryDequeue(err);
    
    return block;
}

DataBlock *CHelperQueue::GetBlockFromQueueOutput()
{
    if (nullptr == m_queueOutput)
    {
        return nullptr;
    }

    // Dequeue the first block
    DATA_BLOCK_ERROR err;
    auto block = m_queueOutput->dequeue(err);

    return block;
}

void CHelperQueue::DeliveryBlockToQueueInput(DataBlock *block)
{
    if (nullptr != m_queueInput)
    {
        m_queueInput->enqueue(block);
    }
}

void CHelperQueue::DeliveryBlockToQueueOutput(DataBlock *block)
{
    if (nullptr != m_queueOutput)
    {
        m_queueOutput->enqueue(block);
    }    
}

void CHelperQueue::ResetQueue()
{
   if (nullptr != m_queueInput)
   {
       m_queueInput->reset();
   }

   if (nullptr != m_queueOutput)
   {
       m_queueOutput->reset();
   }

   AcqQueueAllToInput();
}

void CHelperQueue::AbortQueue()
{
    if (nullptr != m_queueInput)
    {
        m_queueInput->abort();
    }

    if (nullptr != m_queueOutput)
    {
        m_queueOutput->abort();
    }
}

size_t CHelperQueue::GetNumsQueueInput()
{
    if (nullptr == m_queueInput)
    {
        return m_queueInput->getQueuedNums();
    }

    return 0;
}

size_t CHelperQueue::GetNumsQueueOutput()
{
    if (nullptr != m_queueOutput)
    {
        return m_queueOutput->getQueuedNums();
    }

    return 0;
}

bool CHelperQueue::AllocBuffer(int frameBytes, int framesNum)
{
    CHelperRam ram;
    int framesMax = (int)ram.GetToBeSavedFramesMax(frameBytes);

    // There is not enough memory to alloc
    if (framesMax < framesNum)
    {
        return false;
    }
        
    int bufferSize = frameBytes * framesNum;

    try
    {
        m_buffer = std::make_unique<uint8_t[]>(bufferSize);
    }
    catch (...)
    {
        m_buffer = nullptr;
    }

    if (nullptr == m_buffer)
    {
        return false;
    }

    m_data = m_buffer.get();
    m_bufferSize = bufferSize;

    return true;
}

bool CHelperQueue::AllocBlockPool(int frameBytes, int framesNum)
{
    if (nullptr == m_data || 0 == m_bufferSize)
    {
        return false;
    }

    auto data = static_cast<unsigned char *>(m_data);
    m_blockPool = std::make_unique<DataBlockPool>(frameBytes);

    for (int i = 0; i < framesNum; ++i)
    {
        m_blockPool->announceBlock(data);

        data += frameBytes;
    }

    return true;
}

bool CHelperQueue::AllocQueueInput()
{
    if (nullptr == m_blockPool || m_blockPool->getNumBlocks() < 1)
    {
        return false;
    }

    m_queueInput = std::make_unique<DataBlockRing>(m_blockPool->getNumBlocks());

    return true;
}

bool CHelperQueue::AllocQueueOutput()
{
    if (nullptr == m_blockPool || m_blockPool->getNumBlocks() < 1)
    {
        return false;
    }

    m_queueOutput = std::make_unique<DataBlockRing>(m_blockPool->getNumBlocks());

    return true;
}

void CHelperQueue::RevokeBuffer()
{
    m_blockPool = nullptr;
    m_queueInput = nullptr;
    m_queueOutput = nullptr;

    m_data = nullptr;
    m_buffer = nullptr;
    
    m_bufferSize = 0;
}

void CHelperQueue::AcqQueueAllToInput()
{
    if (nullptr == m_queueInput || nullptr == m_queueOutput)
    {
        return;
    }

    // Restore the queue status first
    m_queueInput->reset();
    m_queueOutput->reset();

    auto size = m_blockPool->getNumBlocks();

    for (size_t i = 0; i < size; ++i)
    {
        DataBlock *block = m_blockPool->getDataBlockNoCheck(i);
        m_queueInput->enqueue(block);
    }
}

