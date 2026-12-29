#include "simpledb/metadata/TableManager.hpp"
#include <stdexcept>
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/TableScan.hpp"

namespace simpledb::metadata {

namespace {

constexpr int MAX_SLOTS = 1000;

}

TableManager::TableManager(bool isNew, std::shared_ptr<simpledb::tx::Transaction> tx)
: d_tx(tx) {
    auto tcatSchema = std::make_shared<simpledb::record::Schema>();
    tcatSchema->addStringField("tblname", MAX_NAME_LEN);
    tcatSchema->addIntField("slotsize");
    d_tcatLayout = std::make_shared<simpledb::record::Layout>(*tcatSchema);
    
    auto fcatSchema = std::make_shared<simpledb::record::Schema>();
    fcatSchema->addStringField("tblname", MAX_NAME_LEN);
    fcatSchema->addStringField("fldname", MAX_NAME_LEN);
    fcatSchema->addIntField("type");
    fcatSchema->addIntField("length");
    fcatSchema->addIntField("offset");
    d_fcatLayout = std::make_shared<simpledb::record::Layout>(*fcatSchema);
    
    if (isNew) {
        createTable("tblcat", tcatSchema, d_tx);
        createTable("fldcat", fcatSchema, d_tx);
    }

}

void TableManager::createTable(std::string_view tableName,
                              std::shared_ptr<simpledb::record::Schema> schema,
                              std::shared_ptr<simpledb::tx::Transaction> tx) {
    
    auto layout = std::make_shared<simpledb::record::Layout>(*schema);
    // Insert one record into tblcat
    simpledb::record::TableScan tcatScan(tx, "tblcat", d_tcatLayout);
    tcatScan.insert();
    tcatScan.setString("tblname", tableName);
    tcatScan.setInt("slotsize", layout->slotSize());
    tcatScan.close();
    
    simpledb::record::TableScan fcatScan(tx, "fldcat", d_fcatLayout);
    for (const auto& field : schema->fields()) {
        fcatScan.insert();
        fcatScan.setString("tblname", tableName);
        fcatScan.setString("fldname", field);
        fcatScan.setInt("type", (int)schema->getType(field));
        fcatScan.setInt("length", schema->getLength(field));
        fcatScan.setInt("offset", layout->offset(field));
    }
    fcatScan.close();
}


std::shared_ptr<simpledb::record::Layout> TableManager::getLayout(
    std::string_view tableName,
    std::shared_ptr<simpledb::tx::Transaction> tx) const {
    int size = -1;
    simpledb::record::TableScan tcatScan(tx, "tblcat", d_tcatLayout);
    while (tcatScan.next()) {
        if (tcatScan.getString("tblname") == tableName) {
            size = tcatScan.getInt("slotsize");
            break;
        }
    }
    tcatScan.close();
    if (size == -1) {
        throw std::runtime_error("Table " + std::string(tableName) + " not found");
    }
   auto schema = std::make_shared<simpledb::record::Schema>();
   std::unordered_map<std::string, int> offsets {};
   simpledb::record::TableScan fcatScan(tx, "fldcat", d_fcatLayout);
   while (fcatScan.next()) {
      if (fcatScan.getString("tblname") == tableName) {
         auto field = fcatScan.getString("fldname");
         auto type = (::jdbc::ColumnType)fcatScan.getInt("type");
         auto length = fcatScan.getInt("length");
         auto offset = fcatScan.getInt("offset");
         offsets[field] = offset;
         schema->addField(field, type, length);
         schema->addField(fcatScan.getString("fldname"),
                           (::jdbc::ColumnType)fcatScan.getInt("type"),
                           fcatScan.getInt("length"));
      }
   }
   fcatScan.close();
   return std::make_shared<simpledb::record::Layout>(*schema, offsets, size);
}

} // namespace simpledb::metadata
