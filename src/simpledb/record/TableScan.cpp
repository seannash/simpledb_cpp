#include "simpledb/record/TableScan.hpp"
#include <stdexcept>
#include <any>

namespace simpledb::record {

TableScan::TableScan(std::shared_ptr<simpledb::tx::Transaction> tx,
                     std::string_view tableName,
                     std::shared_ptr<Layout> layout)
: d_tx(tx)
, d_layout(layout)
, d_filename(std::string(tableName) + ".tbl")
, d_currentSlot(-1) {
    if (tx->size(d_filename) == 0) {
        moveToNewBlock();
    } else {
         moveToBlock(0);
    }
}

void TableScan::close() {
    if (d_rp) {
        d_tx->unpin(d_rp->block());
    }
}

bool TableScan::hasField(std::string_view field) {
    return d_layout->schema().hasField(field);
}

void TableScan::beforeFirst() {
    moveToBlock(0);
}

bool TableScan::next() {
    d_currentSlot = d_rp->nextAfter(d_currentSlot);
    while (d_currentSlot < 0) {
        if (atLastBlock()) {
            return false;
        }
        moveToBlock(d_rp->block().number() + 1);
        d_currentSlot = d_rp->nextAfter(d_currentSlot);
    }
    return true;
}

void TableScan::moveToRid(RID rid) {
    close();
    auto blk = simpledb::file::BlockId(d_filename, rid.blockNumber());
    d_rp = std::make_shared<RecordPage>(d_tx, blk, *d_layout);
    d_currentSlot = rid.slot();
}

void TableScan::insert() {
    d_currentSlot = d_rp->insertAfter(d_currentSlot);
    while (d_currentSlot < 0) {
        if (atLastBlock()) {
            moveToNewBlock();
        } else {
            moveToBlock(d_rp->block().number() + 1);
        }
        d_currentSlot = d_rp->insertAfter(d_currentSlot);
    }
}

int TableScan::getInt(std::string_view field) {
    return d_rp->getInt(d_currentSlot, field);
}

std::string TableScan::getString(std::string_view field) {
    return d_rp->getString(d_currentSlot, field);
}

simpledb::query::Constant TableScan::getVal(std::string_view field) {
    if (d_layout->schema().getType(field) == ::jdbc::ColumnType::INT) {
        return simpledb::query::Constant(getInt(field));
    } else if (d_layout->schema().getType(field) == ::jdbc::ColumnType::STRING) {
        return simpledb::query::Constant(getString(field));
    }
    throw std::runtime_error("Invalid field type");
}

void TableScan::setInt(std::string_view field, int value) {
    d_rp->setInt(d_currentSlot, field, value);
}

void TableScan::setString(std::string_view field, std::string_view value) {
    d_rp->setString(d_currentSlot, field, value);
}

void TableScan::setVal(std::string_view field, simpledb::query::Constant value) {
    if (d_layout->schema().getType(field) == ::jdbc::ColumnType::INT) {
        setInt(field, value.asInt());
    } else if (d_layout->schema().getType(field) == ::jdbc::ColumnType::STRING) {
        setString(field, value.asString());
    }
}

RID TableScan::currentRid() {
    return RID(d_rp->block().number(), d_currentSlot);
}

void TableScan::deleteRecord() {
    d_rp->deleteSlot(d_currentSlot);
}

void TableScan::moveToNewBlock() {
    close();
    simpledb::file::BlockId blk = d_tx->append(d_filename);
    d_rp = std::make_shared<RecordPage>(d_tx, blk, *d_layout);
    d_rp->format();
    d_currentSlot = -1;
}

void TableScan::moveToBlock(int blockNumber) {
    close();
    simpledb::file::BlockId blk = simpledb::file::BlockId(d_filename, blockNumber);
    d_rp = std::make_shared<RecordPage>(d_tx, blk, *d_layout);
    d_currentSlot = -1;
}

bool TableScan::atLastBlock() {
    return d_rp->block().number() == d_tx->size(d_filename) - 1;
}

} // namespace simpledb::record
