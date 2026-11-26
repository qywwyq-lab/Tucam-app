#pragma once

#include "DataBlockPool.h"
#include "DataBlockRing.h"

using namespace tu::utils;

class CHelperQueue
{   
public:
    CHelperQueue();
    virtual ~CHelperQueue();

    CHelperQueue(const CHelperQueue &queue) = delete;
    CHelperQueue &operator= (const CHelperQueue &queue) = delete;

    void RevokeBuffer();
    bool AllocAndAnnounceBuffer(int frameBytes, int framesNum = 1);

    DataBlock *GetBlockFromQueueInput();
    DataBlock *GetBlockFromQueueOutput();

    void DeliveryBlockToQueueInput(DataBlock *block);
    void DeliveryBlockToQueueOutput(DataBlock *block);

    void ResetQueue();
    void AbortQueue();
    
    size_t GetNumsQueueInput();
    size_t GetNumsQueueOutput();

protected:

    bool AllocBuffer(int frameBytes, int framesNum);
    bool AllocBlockPool(int frameBytes, int framesNum);
    bool AllocQueueInput();
    bool AllocQueueOutput();

    void AcqQueueAllToInput();

    void *m_data;                   // Raw pointer of data block
    size_t m_bufferSize;            // The size of the data block buffer
    DataBufferPtr m_buffer;         // Smart pointer for data block buffer

    DataBlockPoolPtr m_blockPool;   // The data blocks pool
    DataBlockRingPtr m_queueInput;  // Input buffer queue
    DataBlockRingPtr m_queueOutput; // Output buffer queue
};

using HelperQueuePtr = std::unique_ptr<CHelperQueue>;
using HHelperQueuePtrs = std::vector<HelperQueuePtr>;



