#include "simpledb/record/RecordPage.hpp"
#include <stdexcept>

namespace simpledb::record {

namespace {
constexpr int EMPTY_SLOT = 0;
constexpr int USED_SLOT = 1;
}

RecordPage::RecordPage(simpledb::tx::Transaction& tx, simpledb::file::BlockId blk, std::shared_ptr<const Layout> layout)
    : d_tx(tx)
    , d_page(tx, std::move(blk))
    , d_layout(std::move(layout)) {
}

int RecordPage::getInt(int slot, std::string_view field) {
    int pos = offset(slot) + d_layout->offset(field);
    return d_tx.getInt(d_page.block(), pos);
}

std::string RecordPage::getString(int slot, std::string_view field) {
    int pos = offset(slot) + d_layout->offset(field);
    return d_tx.getString(d_page.block(), pos);
}

void RecordPage::setInt(int slot, std::string_view field, int value) {
    int pos = offset(slot) + d_layout->offset(field);
    d_tx.setInt(d_page.block(), pos, value, true);
}

void RecordPage::setString(int slot, std::string_view field, std::string_view value) {
    int pos = offset(slot) + d_layout->offset(field);
    d_layout->checkLength(field, value);
    d_tx.setString(d_page.block(), pos, std::string(value), true);
}

void RecordPage::format() {
    int slot = 0;
    while (isSlotValid(slot)) {
        d_tx.setInt(d_page.block(), offset(slot), EMPTY_SLOT, false);
        const auto& sch = d_layout->schema();
        for (const auto& field : sch.fields()) {
            int pos = offset(slot) + d_layout->offset(field);
            if (sch.getType(field) == ::jdbc::ColumnType::INT) {
                d_tx.setInt(d_page.block(), pos, 0, false);
            } else {
                d_tx.setString(d_page.block(), pos, "", false);
            }
        }
        ++slot;
    }
}

void RecordPage::deleteSlot(int slot) {
    setFlag(slot, EMPTY_SLOT);
}

int RecordPage::nextAfter(int slot) {
    return searchAfter(slot, USED_SLOT);
}

int RecordPage::insertAfter(int slot) {
    int newSlot = searchAfter(slot, EMPTY_SLOT);
    if (newSlot >= 0) {
        setFlag(newSlot, USED_SLOT);
    }
    return newSlot;
}

int RecordPage::searchAfter(int slot, int flag) {
    slot += 1;
    while (isSlotValid(slot)) {
        if (d_tx.getInt(d_page.block(), offset(slot)) == flag) {
            return slot;
        }
        ++slot;
    }
    return -1;
}

void RecordPage::setFlag(int slot, int flag) {
    int pos = offset(slot);
    d_tx.setInt(d_page.block(), pos, flag, true);
}

bool RecordPage::isSlotValid(int slot) {
    return offset(slot)>=0 && offset(slot+1) <= d_tx.blockSize();
}

int RecordPage::offset(int slot) {
    return slot * d_layout->slotSize();
}

simpledb::file::BlockId RecordPage::block() const {
    return d_page.block();
}

} // namespace simpledb::record
