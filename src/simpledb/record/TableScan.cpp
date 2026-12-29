#include "simpledb/record/TableScan.hpp"
#include <stdexcept>
#include <any>

namespace simpledb::record {

TableScan::TableScan(simpledb::tx::Transaction& tx,
                     std::string_view tableName,
                     std::shared_ptr<const Layout> layout)
: d_tx(tx)
, d_layout(layout)
, d_filename(std::string(tableName) + ".tbl")
, d_currentSlot(-1) {
    if (tx.size(d_filename) == 0) {
        moveToNewBlock();
    } else {
         moveToBlock(0);
    }
}

void TableScan::close() {
    d_rp.reset();
}

RecordPage& TableScan::page() {
    if (!d_rp) {
        throw std::runtime_error("TableScan: the scan is closed");
    }
    return *d_rp;
}

bool TableScan::hasField(std::string_view field) {
    return d_layout->schema().hasField(field);
}

void TableScan::beforeFirst() {
    moveToBlock(0);
}

bool TableScan::next() {
    d_currentSlot = page().nextAfter(d_currentSlot);
    while (d_currentSlot < 0) {
        if (atLastBlock()) {
            return false;
        }
        moveToBlock(page().block().number() + 1);
        d_currentSlot = page().nextAfter(d_currentSlot);
    }
    return true;
}

void TableScan::moveToRid(RID rid) {
    auto blk = simpledb::file::BlockId(d_filename, rid.blockNumber());
    d_rp.emplace(d_tx, blk, d_layout);
    d_currentSlot = rid.slot();
}

void TableScan::insert() {
    d_currentSlot = page().insertAfter(d_currentSlot);
    while (d_currentSlot < 0) {
        if (atLastBlock()) {
            moveToNewBlock();
        } else {
            moveToBlock(page().block().number() + 1);
        }
        d_currentSlot = page().insertAfter(d_currentSlot);
    }
}

int TableScan::getInt(std::string_view field) {
    return page().getInt(d_currentSlot, field);
}

std::string TableScan::getString(std::string_view field) {
    return page().getString(d_currentSlot, field);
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
    page().setInt(d_currentSlot, field, value);
}

void TableScan::setString(std::string_view field, std::string_view value) {
    page().setString(d_currentSlot, field, value);
}

void TableScan::setVal(std::string_view field, simpledb::query::Constant value) {
    if (d_layout->schema().getType(field) == ::jdbc::ColumnType::INT) {
        setInt(field, value.asInt());
    } else if (d_layout->schema().getType(field) == ::jdbc::ColumnType::STRING) {
        setString(field, value.asString());
    }
}

RID TableScan::currentRid() {
    return RID(page().block().number(), d_currentSlot);
}

void TableScan::deleteRecord() {
    page().deleteSlot(d_currentSlot);
}

void TableScan::moveToNewBlock() {
    simpledb::file::BlockId blk = d_tx.append(d_filename);
    d_rp.emplace(d_tx, blk, d_layout);
    page().format();
    d_currentSlot = -1;
}

void TableScan::moveToBlock(int blockNumber) {
    simpledb::file::BlockId blk = simpledb::file::BlockId(d_filename, blockNumber);
    d_rp.emplace(d_tx, blk, d_layout);
    d_currentSlot = -1;
}

bool TableScan::atLastBlock() {
    return page().block().number() == d_tx.size(d_filename) - 1;
}

} // namespace simpledb::record
