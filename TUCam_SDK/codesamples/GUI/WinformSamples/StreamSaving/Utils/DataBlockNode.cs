using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace StreamSaving.Utils
{
    public class DataBlockNode
    {
        int m_id;                // Data block node ID

        DataBlock m_block;         // Pointer to the content of the current data block
        DataBlockNode m_nextNode;  // Pointer to the next data block node
        DataBlockNode m_prevNode;  // Pointer to the previous data block node

        public DataBlockNode(int id = 0, DataBlock block = null)
        {
            m_block = block;
            m_nextNode = null;
            m_prevNode = null;
        }

        public void setDataBlock(DataBlock block) { m_block = block; }
        public void setNextBlock(DataBlockNode node) { m_nextNode = node; }
        public void setPrevBlock(DataBlockNode node) { m_prevNode = node; }

        public DataBlock getDataBlock() { return m_block; }
        public DataBlockNode getNextBlock(){ return m_nextNode; }
        public DataBlockNode getPrevBlock(){ return m_prevNode; }  
    }
}
