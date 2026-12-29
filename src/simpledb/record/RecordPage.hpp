#pragma once

#include "simpledb/tx/PinnedPage.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/file/BlockId.hpp"
#include "simpledb/record/Layout.hpp"

namespace simpledb::record {

// The block stays pinned for as long as the object lives.
class RecordPage {
public:
    RecordPage(simpledb::tx::Transaction& tx, simpledb::file::BlockId blk, std::shared_ptr<const Layout> layout);

    int getInt(int slot, std::string_view field);
    std::string getString(int slot, std::string_view field);
    void setInt(int slot, std::string_view field, int value);
    void setString(int slot, std::string_view field, std::string_view value);
    void format();
    void deleteSlot(int slot);
    
    int nextAfter(int slot);
    int insertAfter(int slot);
    
    bool isSlotValid(int slot);

    simpledb::file::BlockId block() const;
    
private:
    simpledb::tx::Transaction& d_tx;
    simpledb::tx::PinnedPage d_page;
    std::shared_ptr<const Layout> d_layout;

    int offset(int slot);
    
    void setFlag(int slot, int flag);
    int searchAfter(int slot, int flag);
};
} // namespace simpledb::record