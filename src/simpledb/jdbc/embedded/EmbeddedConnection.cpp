#include "EmbeddedConnection.hpp"
#include "simpledb/jdbc/StatementAdapter.hpp"
#include "jdbc/SQLException.hpp"

#include "simpledb/jdbc/embedded/EmbeddedStatement.hpp"

namespace simpledb::jdbc::embedded {

EmbeddedConnection::EmbeddedConnection(std::unique_ptr<server::SimpleDB> db)
: d_db(std::move(db))
, d_currentTx(d_db->newTx())
{}

std::unique_ptr<::jdbc::Statement> EmbeddedConnection::createStatement() {
    if (!d_db) {
        throw ::jdbc::SQLException("Connection is closed");
    }
    return std::make_unique<EmbeddedStatement>(shared_from_this(), d_db->planner());
}

void EmbeddedConnection::close() {
    if (!d_db) {
        return;  // already closed
    }
    d_currentTx->commit();
    d_currentTx.reset();
    d_db.reset();
}

void EmbeddedConnection::commit() {
    if (!d_db) {
        throw ::jdbc::SQLException("Connection is closed");
    }
    d_currentTx->commit();
    d_currentTx = d_db->newTx();
}

void EmbeddedConnection::rollback() {
    if (!d_db) {
        throw ::jdbc::SQLException("Connection is closed");
    }
    if (!d_currentTx) {
        throw ::jdbc::SQLException("No transaction is active");
    }
    d_currentTx->rollback();
    d_currentTx = d_db->newTx();
}

std::shared_ptr<simpledb::tx::Transaction> EmbeddedConnection::getTransaction() const {
    if (!d_db) {
        throw ::jdbc::SQLException("Connection is closed");
    }
    return d_currentTx;
};

} // namespace simpledb::jdbc::embedded 
