#pragma once

#include <memory>
#include <string_view>

#include <optional>

#include "simpledb/query/Constant.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/RID.hpp"
#include "simpledb/record/RecordPage.hpp"
#include "simpledb/query/UpdateScan.hpp"

namespace simpledb::record {

class TableScan : public simpledb::query::UpdateScan {
public:
    TableScan(simpledb::tx::Transaction& tx,
              std::string_view tableName,
              std::shared_ptr<const Layout> layout);

    // Releases the current block. Closing twice is harmless, and so is not
    // closing at all: the destructor releases the block too.
    void close() override;
    bool hasField(std::string_view field) override;
    
    void beforeFirst() override;
    bool next() override;
    void moveToRid(RID rid) override;
    void insert() override;

    int getInt(std::string_view field) override;
    std::string getString(std::string_view field) override;
    simpledb::query::Constant getVal(std::string_view field) override;
    void setInt(std::string_view field, int value) override;
    void setString(std::string_view field, std::string_view value) override;
    void setVal(std::string_view field, simpledb::query::Constant value) override;
    RID currentRid() override;
    
    void deleteRecord() override;

private:
    simpledb::tx::Transaction& d_tx;
    std::shared_ptr<const simpledb::record::Layout> d_layout;
    std::optional<RecordPage> d_rp;  // empty while the scan is closed
    std::string d_filename;
    int d_currentSlot;

    void moveToNewBlock();
    void moveToBlock(int blockNumber);
    bool atLastBlock();
    RecordPage& page();  // throws if the scan is closed
    
};


} // namespace simpledb::record