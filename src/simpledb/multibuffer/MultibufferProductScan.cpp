#include "simpledb/multibuffer/MultibufferProductScan.hpp"
#include "simpledb/multibuffer/BufferNeeds.hpp"
#include "simpledb/multibuffer/ChunkScan.hpp"

namespace simpledb::multibuffer {

MultibufferProductScan::MultibufferProductScan(
      std::shared_ptr<simpledb::tx::Transaction> tx,
      std::shared_ptr<simpledb::query::Scan> lhsscan,
      std::string tblname,
      simpledb::record::Layout layout)
: d_tx(std::move(tx))
, d_lhsscan(std::move(lhsscan))
, d_filename(tblname + ".tbl")
, d_layout(std::move(layout))
{
    d_filesize = d_tx->size(d_filename);
    int available = d_tx->availableBuffers();
    d_chunksize = BufferNeeds::bestFactor(available, d_filesize);
    beforeFirst();
}

void MultibufferProductScan::close() {
    d_prodscan->close();
}

void MultibufferProductScan::beforeFirst() {
    d_nextblknum = 0;
    useNextChunk();
}

bool MultibufferProductScan::next() {
    while (!d_prodscan->next()) {
        if (!useNextChunk()) {
            return false;
        }
    }
    return true;
}

int MultibufferProductScan::getInt(std::string_view field) {
    return d_prodscan->getInt(field);
}

std::string MultibufferProductScan::getString(std::string_view field) {
    return d_prodscan->getString(field);
}

simpledb::query::Constant MultibufferProductScan::getVal(std::string_view field) {
    return d_prodscan->getVal(field);
}

bool MultibufferProductScan::hasField(std::string_view field) {
    return d_prodscan->hasField(field);
}

bool MultibufferProductScan::useNextChunk() {
    if (d_rhsscan) {
        d_rhsscan->close();
    }
    if (d_nextblknum >= d_filesize) {
        return false;
    }
    int end = d_nextblknum + d_chunksize - 1;
    if (end >= d_filesize) {
        end = d_filesize - 1;
    }
    d_rhsscan = std::make_shared<ChunkScan>(d_tx, d_filename, d_layout, d_nextblknum, end);
    d_lhsscan->beforeFirst();
    d_prodscan = std::make_shared<simpledb::query::ProductScan>(d_lhsscan, d_rhsscan);
    d_nextblknum = end + 1;
    return true;
}

} // namespace simpledb::multibuffer 