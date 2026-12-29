#pragma once

#include "simpledb/jdbc/ConnectionAdapter.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "jdbc/Statement.hpp"
#include <memory>

namespace simpledb::jdbc::embedded {

// Statements and result sets share ownership of their connection, so it has to be
// created with std::make_shared, as EmbeddedDriver does.
class EmbeddedConnection : public simpledb::jdbc::ConnectionAdapter,
                           public std::enable_shared_from_this<EmbeddedConnection> {
public:
    explicit EmbeddedConnection(std::unique_ptr<server::SimpleDB> db);
    ~EmbeddedConnection() = default;

    // Statement creation
    std::unique_ptr<::jdbc::Statement> createStatement() override;

    // Connection management
    void close() override;

    // Transaction management
    void commit() override;
    void rollback() override;

    std::shared_ptr<simpledb::tx::Transaction> getTransaction() const;

private:
    std::unique_ptr<simpledb::server::SimpleDB> d_db;
    // Shared with open result sets, whose scans refer to it.
    std::shared_ptr<simpledb::tx::Transaction> d_currentTx;
};

} // namespace simpledb::jdbc::embedded
