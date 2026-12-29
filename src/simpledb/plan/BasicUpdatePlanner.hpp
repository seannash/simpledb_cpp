
#pragma once

#include "simpledb/plan/UpdatePlanner.hpp"

namespace simpledb::plan {

class BasicUpdatePlanner: public UpdatePlanner {
public:
    BasicUpdatePlanner(std::shared_ptr<metadata::MetadataManager> metadataManager);
    ~BasicUpdatePlanner() = default;

    int executeInsert(const parse::InsertData& data, tx::Transaction& tx) override;
    int executeDelete(const parse::DeleteData& data, tx::Transaction& tx) override;
    int executeModify(const parse::ModifyData& data, tx::Transaction& tx) override;
    int executeCreateTable(const parse::CreateTableData& data, tx::Transaction& tx) override;
    int executeCreateView(const parse::CreateViewData& data, tx::Transaction& tx) override;
    int executeCreateIndex(const parse::CreateIndexData& data, tx::Transaction& tx) override;

private:
    std::shared_ptr<metadata::MetadataManager> d_metadataManager;
};

} // namespace simpledb::plan