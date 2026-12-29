#pragma once

#include "simpledb/jdbc/ResultSetAdapter.hpp"
#include "simpledb/query/Scan.hpp"
#include "simpledb/plan/Plan.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/jdbc/embedded/EmbeddedConnection.hpp"
#include "simpledb/jdbc/embedded/EmbeddedMetadata.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "jdbc/MetaData.hpp"
#include <memory>
#include <string>

namespace simpledb::jdbc::embedded {

class EmbeddedResultSet : public simpledb::jdbc::ResultSetAdapter {
public:
    EmbeddedResultSet(std::shared_ptr<plan::Plan> plan,
                      std::shared_ptr<EmbeddedConnection> conn,
                      std::shared_ptr<tx::Transaction> tx);
    ~EmbeddedResultSet() = default;

    bool next() override;
    std::string getString(const std::string& columnLabel) override;
    int getInt(const std::string& columnLabel) override;
    void close() override;
    const ::jdbc::MetaData& getMetaData() override;

private:
    // The scan refers to the transaction, so the transaction has to be declared
    // first and destroyed last. It stays usable if the connection moves on.
    std::shared_ptr<EmbeddedConnection> d_conn;
    std::shared_ptr<tx::Transaction> d_tx;
    std::shared_ptr<plan::Plan> d_plan;
    std::unique_ptr<query::Scan> d_scan;
    EmbeddedMetadata d_metaData;
};

} // namespace simpledb::jdbc::embedded
