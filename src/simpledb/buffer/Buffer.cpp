#include "simpledb/buffer/Buffer.hpp"

namespace simpledb::buffer {

Buffer::Buffer(std::shared_ptr<simpledb::file::FileManager> fileManager, 
              std::shared_ptr<simpledb::log::LogManager> logManager)
    : d_fileManager(fileManager)
    , d_logManager(logManager)
    , d_page(fileManager->blockSize())
    , d_pins(0)
    , d_modifyingTx(-1)
    , d_modifyingLsn(-1)
    , d_blockId(simpledb::file::BlockId("",0))
{
}

Buffer::~Buffer() {
}

simpledb::file::Page& Buffer::contents() {
    return d_page;
}

simpledb::file::BlockId Buffer::block() {
    return d_blockId;
}

bool Buffer::isPinned() {
    return d_pins > 0;
}

void Buffer::setModified(int txnum, int lsn) {
    d_modifyingTx = txnum;
    if (lsn >= 0) {
        d_modifyingLsn = lsn;
    }
}

int Buffer::modifingTx() {
    return d_modifyingTx;
}

void Buffer::assignToBlock(const simpledb::file::BlockId& blk) {
    flush();
    d_blockId = blk;
    d_fileManager->read(d_blockId, &d_page);
    d_pins = 0;
}

void Buffer::flush() {
    if (d_modifyingTx >= 0) {
        d_logManager->flush(d_modifyingLsn);
        d_fileManager->write(d_blockId, &d_page);
        d_modifyingTx = -1;
    }
}

void Buffer::pin() {
    d_pins++;
}

void Buffer::unpin() {
    d_pins--;
}

} // namespace simpledb::buffer
