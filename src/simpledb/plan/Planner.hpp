#pragma once

#include "simpledb/plan/QueryPlanner.hpp"
#include "simpledb/plan/UpdatePlanner.hpp"
#include "simpledb/parse/Parser.hpp"
#include "simpledb/parse/QueryData.hpp"
#include "simpledb/parse/InsertData.hpp"
#include "simpledb/parse/DeleteData.hpp"
#include "simpledb/parse/ModifyData.hpp"
#include "simpledb/parse/CreateTableData.hpp"
#include "simpledb/parse/CreateViewData.hpp"
#include "simpledb/parse/CreateIndexData.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <memory>
#include <string>
#include <variant>

namespace simpledb::plan {

class Planner {
public:
    Planner(std::shared_ptr<QueryPlanner> qplanner, std::shared_ptr<UpdatePlanner> uplanner);
    ~Planner() = default;

    std::shared_ptr<Plan> createQueryPlan(const std::string& qry, std::shared_ptr<tx::Transaction> tx);
    int executeUpdate(const std::string& cmd, std::shared_ptr<tx::Transaction> tx);

private:
    std::shared_ptr<QueryPlanner> d_qplanner;
    std::shared_ptr<UpdatePlanner> d_uplanner;

};

} // namespace simpledb::plan 