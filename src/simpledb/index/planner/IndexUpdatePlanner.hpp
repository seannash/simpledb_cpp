#pragma once

#include <memory>
#include <string>

#include "simpledb/parse/Parser.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/plan/UpdatePlanner.hpp"

namespace simpledb::index::planner {


class IndexUpdatePlanner : public simpledb::plan::UpdatePlanner {
public:

    explicit IndexUpdatePlanner(std::shared_ptr<simpledb::metadata::MetadataManager> mdm);

    int executeInsert(const simpledb::parse::InsertData& data, simpledb::tx::Transaction& tx) override;
    int executeDelete(const simpledb::parse::DeleteData& data, simpledb::tx::Transaction& tx) override;
    int executeModify(const simpledb::parse::ModifyData& data, simpledb::tx::Transaction& tx) override;

    int executeCreateTable(const simpledb::parse::CreateTableData& data, simpledb::tx::Transaction& tx) override;
    int executeCreateView(const simpledb::parse::CreateViewData& data, simpledb::tx::Transaction& tx) override;
    int executeCreateIndex(const simpledb::parse::CreateIndexData& data, simpledb::tx::Transaction& tx) override;

private:
    std::shared_ptr<simpledb::metadata::MetadataManager> d_mdm;
};

} // namespace simpledb::index::planner 