#pragma once

#include <memory>
#include <string_view>
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/record/Layout.hpp"

namespace simpledb::metadata {

class TableManager {
public:
    static constexpr int MAX_NAME_LEN = 16;
    TableManager(bool isNew, std::shared_ptr<simpledb::tx::Transaction> tx);
    ~TableManager() = default;

    void createTable(std::string_view tableName,
                     std::shared_ptr<simpledb::record::Schema> schema,
                     std::shared_ptr<simpledb::tx::Transaction> tx);
    std::shared_ptr<simpledb::record::Layout> getLayout(std::string_view tableName,
                                                        std::shared_ptr<simpledb::tx::Transaction> tx) const;

private:
    std::shared_ptr<simpledb::tx::Transaction> d_tx;
    std::shared_ptr<simpledb::record::Layout> d_tcatLayout;
    std::shared_ptr<simpledb::record::Layout> d_fcatLayout;

};

} // namespace simpledb::metadata