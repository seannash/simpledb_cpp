#pragma once

#include "simpledb/tx/Transaction.hpp"
#include "simpledb/metadata/TableManager.hpp"
#include "simpledb/record/Schema.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace simpledb::metadata {

class ViewManager {
public:
    ViewManager(bool isNew, std::shared_ptr<simpledb::metadata::TableManager> tblManager, std::shared_ptr<simpledb::tx::Transaction> tx);
    ~ViewManager() = default;
    
    void createView(std::string_view viewName, std::string_view vdef, std::shared_ptr<simpledb::tx::Transaction> tx);
    std::string getViewDef(std::string_view viewName, std::shared_ptr<simpledb::tx::Transaction> tx);

private:
    std::shared_ptr<simpledb::metadata::TableManager> d_tblManager;
       
};

} // namespace simpledb::metadata

