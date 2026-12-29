#include "simpledb/multibuffer/MultibufferProductScan.hpp"
#include "simpledb/multibuffer/BufferNeeds.hpp"
#include "simpledb/multibuffer/ChunkScan.hpp"

#include <algorithm>

namespace simpledb::multibuffer {

MultibufferProductScan::MultibufferProductScan(
      simpledb::tx::Transaction& tx,
      std::unique_ptr<simpledb::query::Scan> lhsscan,
      std::string tblname,
      std::shared_ptr<const simpledb::record::Layout> layout)
: d_tx(tx)
, d_lhsscan(std::move(lhsscan))
, d_filename(tblname + ".tbl")
, d_layout(std::move(layout))
{
    d_filesize = d_tx.size(d_filename);
    int available = d_tx.availableBuffers();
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
    if (d_nextblknum >= d_filesize) {
        return false;
    }
    int end = std::min(d_nextblknum + d_chunksize, d_filesize) - 1;
    // Let go of the previous chunk before pinning the next one.
    if (d_prodscan) {
        d_prodscan->releaseRight();
    }
    auto chunk = std::make_unique<ChunkScan>(d_tx, d_filename, d_layout, d_nextblknum, end);
    if (d_prodscan) {
        d_prodscan->setRight(std::move(chunk));
    } else {
        d_prodscan = std::make_unique<simpledb::query::ProductScan>(std::move(d_lhsscan), std::move(chunk));
    }
    d_nextblknum = end + 1;
    return true;
}

} // namespace simpledb::multibuffer 
