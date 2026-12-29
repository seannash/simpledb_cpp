
#include "EmbeddedStatement.hpp"
#include "simpledb/jdbc/embedded/EmbeddedResultSet.hpp"

namespace simpledb::jdbc::embedded {

EmbeddedStatement::EmbeddedStatement(std::shared_ptr<EmbeddedConnection> conn, std::shared_ptr<plan::Planner> planner)
: d_conn(std::move(conn))
, d_planner(planner)
{}

std::unique_ptr<::jdbc::ResultSet> EmbeddedStatement::executeQuery(std::string_view sql) {
    try {
        auto tx = d_conn->getTransaction();
        // FIXME: Convert to string_view
        auto plan = d_planner->createQueryPlan(std::string(sql), *tx);
        return std::make_unique<simpledb::jdbc::embedded::EmbeddedResultSet>(plan, d_conn, tx);
    } catch (const std::exception& e) {
        d_conn->rollback();
        throw ::jdbc::SQLException(e.what());
    }
}

int EmbeddedStatement::executeUpdate(std::string_view sql) {
    try {
        auto tx = d_conn->getTransaction();
        // FIXME: Convert to string_view
        auto result = d_planner->executeUpdate(std::string(sql), *tx);
        d_conn->commit();
        return result;
    } catch (const std::exception& e) {
        d_conn->rollback();
        throw ::jdbc::SQLException(e.what());
    }
}

void EmbeddedStatement::close() {
};

} // namespace simpledb::jdbc::embedded
