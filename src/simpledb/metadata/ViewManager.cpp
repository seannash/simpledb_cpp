#include "simpledb/metadata/ViewManager.hpp"
#include <stdexcept>

#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/RecordPage.hpp"
#include "simpledb/record/Schema.hpp"
#include "jdbc/ColumnTypes.hpp"
#include "simpledb/record/TableScan.hpp"
namespace simpledb::metadata {

namespace {
const std::string VIEWCAT_VIEWDEF_LEN = "viewdef_len";
const int MAX_VIEW_DEF = 100;
}

ViewManager::ViewManager(bool isNew, 
                        std::shared_ptr<simpledb::metadata::TableManager> tblManager,
                        std::shared_ptr<simpledb::tx::Transaction> tx)
: d_tblManager(tblManager)
{
    if (isNew) {
        auto schema = std::make_shared<simpledb::record::Schema>();
        schema->addField("viewname", ::jdbc::ColumnType::STRING, TableManager::MAX_NAME_LEN);
        schema->addField("viewdef", ::jdbc::ColumnType::STRING, MAX_VIEW_DEF);
        d_tblManager->createTable("viewcat", schema, tx);
    }
}

void ViewManager::createView(std::string_view viewName, 
                            std::string_view vdef,
                            std::shared_ptr<simpledb::tx::Transaction> tx) {
    auto layout = d_tblManager->getLayout("viewcat", tx);
    simpledb::record::TableScan ts(tx, "viewcat", layout);
    ts.insert();
    ts.setString("viewname", viewName);
    ts.setString("viewdef", vdef);
    ts.close();
}

std::string ViewManager::getViewDef(std::string_view viewName,
                                    std::shared_ptr<simpledb::tx::Transaction> tx) {
    std::string result;
    auto layout = d_tblManager->getLayout("viewcat", tx);
    simpledb::record::TableScan ts(tx, "viewcat", layout);
    while (ts.next()) {
        if (ts.getString("viewname") == viewName) {
            result = ts.getString("viewdef");
            break;
        }
    }
    ts.close();
    return result;
}

} // namespace simpledb::metadata
