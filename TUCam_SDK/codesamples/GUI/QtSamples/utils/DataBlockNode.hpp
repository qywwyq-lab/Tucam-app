/*
 * This class is data block buffer ring node, containing pointers to the next and previous nodes.
 *
 * Note: Please use a compiler that supports C++11 or higher standards.
 *
 * @author zhang ren
 */
#ifndef _DATA_BLOCK_NODE_HPP_
#define _DATA_BLOCK_NODE_HPP_

#include "DataBlock.hpp"

namespace tu {
namespace utils {

class DataBlockNode
{   
public:
    explicit DataBlockNode(size_t id = 0, DataBlock *block = nullptr)
        : m_id(id)
        , m_block(block)
        , m_nextNode(nullptr)
        , m_prevNode(nullptr)
    {

    }

    DataBlockNode(const DataBlockNode &node) = delete;
    DataBlockNode &operator= (const DataBlockNode &node) = delete;

    virtual ~DataBlockNode()
    {
        m_block = nullptr;
        m_nextNode = nullptr;
        m_prevNode = nullptr;
    }

    inline void setDataBlock(DataBlock *block) { m_block = block; }
    inline void setNextBlock(DataBlockNode *node) { m_nextNode = node; }
    inline void setPrevBlock(DataBlockNode *node) { m_prevNode = node; }
    
    inline DataBlock *getDataBlock() const { return m_block; }
    inline DataBlockNode *getNextBlock() const { return m_nextNode; }
    inline DataBlockNode *getPrevBlock() const { return m_prevNode; }  

protected:

    size_t m_id;                // Data block node ID

    DataBlock *m_block;         // Pointer to the content of the current data block
    DataBlockNode *m_nextNode;  // Pointer to the next data block node
    DataBlockNode *m_prevNode;  // Pointer to the previous data block node
};

using DataBlockNodePtr = std::unique_ptr<DataBlockNode>;
using DataBlockNodePtrs = std::vector<DataBlockNodePtr>;
  
}   // namespace utils
}   // namespace tu

#endif  // _USB_DATA_BLOCK_NODE_HPP_

