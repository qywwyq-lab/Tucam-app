/*   
 * This class is data block buffer, mainly used to store data block node information.
 * Memory buffers can be created externally or internally.
 * 
 * Note: Please use a compiler that supports C++11 or higher standards
 *
 * @author zhang ren 
*/
#ifndef _DATA_BLOCK_HPP_
#define _DATA_BLOCK_HPP_

#include <vector>
#include <string>
#include <memory>

namespace tu {
namespace utils {

using DataBufferPtr = std::unique_ptr<uint8_t[]>;   // data buffer

// Reference the GenICam standard GC_ERROR
enum DATA_BLOCK_ERROR : int32_t
{
    DB_ERR_SUCCESS           = 0,
    DB_ERR_ERROR             = -1001,
    DB_ERR_INVALID_PARAMETER = -1009,
    DB_ERR_TIMEOUT           = -1011,   /* GenTL v1.1 */
    DB_ERR_ABORT             = -1012,   /* GenTL v1.1 */
    DB_ERR_INVALID_BUFFER    = -1013,   /* GenTL v1.1 */
    DB_ERR_BUFFER_TOO_SMALL  = -1016,   /* GenTL v1.4 */
    DB_ERR_INVALID_INDEX     = -1017,   /* GenTL v1.4 */
    DB_ERR_INVALID_VALUE     = -1019,   /* GenTL v1.4 */
    DB_ERR_OUT_OF_MEMORY     = -1021,   /* GenTL v1.4 */
    DB_ERR_BUSY              = -1022,   /* GenTL v1.5 */
};

class DataBlock
{   
public:
    explicit DataBlock(const size_t &id = 0)
        : m_id(id)
        , m_bufferSize(0)
        , m_isBusy(false)
        , m_data(nullptr)
        , m_buffer(nullptr)
    {

    }

    DataBlock(const DataBlock &block) = delete;
    DataBlock &operator= (const DataBlock &block) = delete;

    virtual ~DataBlock()
    {
        m_data = nullptr;
        m_buffer = nullptr;
    }
  
    inline size_t getID() const { return m_id; }
    inline void *getDataPtr() const { return m_data; }
    inline bool isVaild() const { return (nullptr != m_data); }
    inline size_t getBufferSize() const { return m_bufferSize; }

    inline bool isBusy() const { return m_isBusy; }
    inline void setBusyState(bool isBusy = false) { m_isBusy = isBusy; }

    inline DATA_BLOCK_ERROR clear()
    {
        if (m_isBusy)
        {
            return DB_ERR_BUSY;
        }            

        if (nullptr == m_data)
        {
            return DB_ERR_INVALID_BUFFER;
        }            

        memset(m_data, 0, m_bufferSize);

        return DB_ERR_SUCCESS;
    }

    inline DATA_BLOCK_ERROR announceBuffer(void *buffer, size_t size)
    {
        if (m_isBusy)
        {
            return DB_ERR_BUSY;
        }

        if (nullptr == buffer || size < 1)
        {
            return DB_ERR_INVALID_PARAMETER;
        }           

        m_data = buffer;
        m_bufferSize = size;

        return clear();
    }

    inline DATA_BLOCK_ERROR allocAndAnnounceBuffer(size_t size)
    {
        if (m_isBusy)
        {
            return DB_ERR_BUSY;
        }       

        if (size < 1)
        {
            return DB_ERR_INVALID_PARAMETER;
        }

        if (nullptr == m_buffer || m_bufferSize < size)
        {
            try
            {
                m_buffer = std::make_unique<uint8_t[]>(size);
                m_bufferSize = size;
            }
            catch (...)
            {
                m_buffer = nullptr;
            }            
        }

        if (nullptr == m_buffer)
        {
            return DB_ERR_INVALID_BUFFER;
        }            

        m_data = m_buffer.get();

        return clear();
    }    

protected:

    size_t m_id;                // Data Block ID
    size_t m_bufferSize;        // The size of the data block buffer

    bool m_isBusy;              // Is the data block in a busy state
    
    void *m_data;               // Raw pointer of data block
    DataBufferPtr m_buffer;     // Smart pointer for data block buffer
};

using DataBlockPtr = std::unique_ptr<DataBlock>;
using DataBlockPtrs = std::vector<DataBlockPtr>;
  
}   // namespace utils
}   // namespace tu

#endif  // _USB_DATA_BLOCK_HPP_

