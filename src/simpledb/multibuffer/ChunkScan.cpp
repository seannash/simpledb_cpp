#include "simpledb/multibuffer/ChunkScan.hpp"
#include "simpledb/file/BlockId.hpp"
#include <stdexcept>

namespace simpledb::multibuffer {

ChunkScan::ChunkScan(std::shared_ptr<simpledb::tx::Transaction> tx,
                     std::string filename,
                     simpledb::record::Layout layout,
                     int startbnum,
                     int endbnum)
    : d_tx(std::move(tx))
    , d_filename(std::move(filename))
    , d_layout(std::move(layout))
    , d_startbnum(startbnum)
    , d_endbnum(endbnum)
{
    for (int i = startbnum; i <= endbnum; i++) {
        simpledb::file::BlockId blk(d_filename, i);
        d_buffs.push_back(std::make_shared<simpledb::record::RecordPage>(d_tx, blk, d_layout));
    }
    moveToBlock(startbnum);
}

void ChunkScan::close() {
    for (size_t i = 0; i < d_buffs.size(); i++) {
        simpledb::file::BlockId blk(d_filename, d_startbnum + static_cast<int>(i));
        d_tx->unpin(blk);
    }
}

void ChunkScan::beforeFirst() {
    moveToBlock(d_startbnum);
}

bool ChunkScan::next() {
    d_currentslot = d_rp->nextAfter(d_currentslot);
    while (d_currentslot < 0) {
        if (d_currentbnum == d_endbnum) {
            return false;
        }
        moveToBlock(d_rp->block().number() + 1);
        d_currentslot = d_rp->nextAfter(d_currentslot);
    }
    return true;
}

int ChunkScan::getInt(std::string_view field) {
    return d_rp->getInt(d_currentslot, std::string(field));
}

std::string ChunkScan::getString(std::string_view field) {
    return d_rp->getString(d_currentslot, std::string(field));
}

simpledb::query::Constant ChunkScan::getVal(std::string_view field) {
    if (d_layout.schema().getType(std::string(field)) == jdbc::ColumnType::INT) {
        return simpledb::query::Constant(getInt(field));
    } else {
        return simpledb::query::Constant(getString(field));
    }
}

bool ChunkScan::hasField(std::string_view field) {
    return d_layout.schema().hasField(std::string(field));
}

void ChunkScan::moveToBlock(int blknum) {
    d_currentbnum = blknum;
    d_rp = d_buffs[d_currentbnum - d_startbnum];
    d_currentslot = -1;
}

} // namespace simpledb::multibuffer 