
#pragma once

#include "simpledb/plan/QueryPlanner.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/parse/InsertData.hpp"
#include "simpledb/parse/DeleteData.hpp"
#include "simpledb/parse/ModifyData.hpp"
#include "simpledb/parse/CreateTableData.hpp"
#include "simpledb/parse/CreateViewData.hpp"
#include "simpledb/parse/CreateIndexData.hpp"

#include <memory>

namespace simpledb::plan {

class UpdatePlanner {
public:
    virtual ~UpdatePlanner() = default;

    virtual int executeInsert(const simpledb::parse::InsertData& data, std::shared_ptr<simpledb::tx::Transaction> tx) = 0;
    virtual int executeDelete(const simpledb::parse::DeleteData& data, std::shared_ptr<simpledb::tx::Transaction> tx) = 0;
    virtual int executeModify(const simpledb::parse::ModifyData& data, std::shared_ptr<simpledb::tx::Transaction> tx) = 0;
    virtual int executeCreateTable(const simpledb::parse::CreateTableData& data, std::shared_ptr<simpledb::tx::Transaction> tx) = 0;
    virtual int executeCreateView(const simpledb::parse::CreateViewData& data, std::shared_ptr<simpledb::tx::Transaction> tx) = 0;
    virtual int executeCreateIndex(const simpledb::parse::CreateIndexData& data, std::shared_ptr<simpledb::tx::Transaction> tx) = 0;

};

} // namespace simpledb::plan