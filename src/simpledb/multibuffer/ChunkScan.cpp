#include "simpledb/multibuffer/ChunkScan.hpp"
#include "simpledb/file/BlockId.hpp"
#include <stdexcept>

namespace simpledb::multibuffer {

ChunkScan::ChunkScan(simpledb::tx::Transaction& tx,
                     std::string filename,
                     std::shared_ptr<const simpledb::record::Layout> layout,
                     int startbnum,
                     int endbnum)
    : d_filename(std::move(filename))
    , d_layout(std::move(layout))
    , d_startbnum(startbnum)
    , d_endbnum(endbnum)
{
    for (int i = startbnum; i <= endbnum; i++) {
        simpledb::file::BlockId blk(d_filename, i);
        d_buffs.emplace_back(tx, std::move(blk), d_layout);
    }
    moveToBlock(startbnum);
}

void ChunkScan::close() {
    d_buffs.clear();
}

simpledb::record::RecordPage& ChunkScan::page() {
    return d_buffs.at(d_currentbnum - d_startbnum);  // throws if the scan is closed
}

void ChunkScan::beforeFirst() {
    moveToBlock(d_startbnum);
}

bool ChunkScan::next() {
    d_currentslot = page().nextAfter(d_currentslot);
    while (d_currentslot < 0) {
        if (d_currentbnum == d_endbnum) {
            return false;
        }
        moveToBlock(page().block().number() + 1);
        d_currentslot = page().nextAfter(d_currentslot);
    }
    return true;
}

int ChunkScan::getInt(std::string_view field) {
    return page().getInt(d_currentslot, std::string(field));
}

std::string ChunkScan::getString(std::string_view field) {
    return page().getString(d_currentslot, std::string(field));
}

simpledb::query::Constant ChunkScan::getVal(std::string_view field) {
    if (d_layout->schema().getType(std::string(field)) == jdbc::ColumnType::INT) {
        return simpledb::query::Constant(getInt(field));
    } else {
        return simpledb::query::Constant(getString(field));
    }
}

bool ChunkScan::hasField(std::string_view field) {
    return d_layout->schema().hasField(std::string(field));
}

void ChunkScan::moveToBlock(int blknum) {
    d_currentbnum = blknum;
    d_currentslot = -1;
}

} // namespace simpledb::multibuffer 
