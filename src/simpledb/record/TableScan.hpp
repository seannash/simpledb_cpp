#pragma once

#include <memory>
#include <string_view>

#include "simpledb/query/Constant.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/RID.hpp"
#include "simpledb/record/RecordPage.hpp"
#include "simpledb/query/UpdateScan.hpp"

namespace simpledb::record {

class TableScan : public simpledb::query::UpdateScan {
public:
    TableScan(std::shared_ptr<simpledb::tx::Transaction> tx,
              std::string_view tableName,
              std::shared_ptr<Layout> layout);

    void close();
    bool hasField(std::string_view field);
    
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
    std::shared_ptr<simpledb::tx::Transaction> d_tx;
    std::shared_ptr<simpledb::record::Layout> d_layout;
    std::shared_ptr<simpledb::record::RecordPage> d_rp;
    std::string d_filename;;
    int d_currentSlot;

    void moveToNewBlock();
    void moveToBlock(int blockNumber);
    bool atLastBlock();
    
};


} // namespace simpledb::record