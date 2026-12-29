#pragma once

#include "simpledb/plan/Plan.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/query/Predicate.hpp"
#include "simpledb/metadata/MetadataManager.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/multibuffer/MultibufferProductPlan.hpp"

#include <memory>
#include <string>
#include <unordered_map>

namespace simpledb::opt {

class TablePlanner {
public:

   TablePlanner(std::string tblname,
                simpledb::query::Predicate mypred,
                std::shared_ptr<simpledb::tx::Transaction> tx,
                std::shared_ptr<simpledb::metadata::MetadataManager> mdm);
   
   std::shared_ptr<simpledb::plan::Plan> makeSelectPlan();
   
   std::shared_ptr<simpledb::plan::Plan> makeJoinPlan(
       std::shared_ptr<simpledb::plan::Plan> current);
   
   std::shared_ptr<simpledb::plan::Plan> makeProductPlan(
       std::shared_ptr<simpledb::plan::Plan> current);
   
private:
   std::shared_ptr<simpledb::plan::Plan> makeIndexSelect();
   std::shared_ptr<simpledb::plan::Plan> makeIndexJoin(
       std::shared_ptr<simpledb::plan::Plan> current,
       const simpledb::record::Schema& currsch);
   std::shared_ptr<simpledb::plan::Plan> makeProductJoin(
       std::shared_ptr<simpledb::plan::Plan> current,
       const simpledb::record::Schema& currsch);
   std::shared_ptr<simpledb::plan::Plan> addSelectPred(
       std::shared_ptr<simpledb::plan::Plan> p);
   std::shared_ptr<simpledb::plan::Plan> addJoinPred(
       std::shared_ptr<simpledb::plan::Plan> p,
       const simpledb::record::Schema& currsch);

   std::shared_ptr<simpledb::plan::Plan> d_myplan;
   simpledb::query::Predicate d_mypred;
   simpledb::record::Schema d_myschema;
   std::map<std::string, simpledb::metadata::IndexInfo> d_indexes;
   std::shared_ptr<simpledb::tx::Transaction> d_tx;
};

} // namespace simpledb::opt