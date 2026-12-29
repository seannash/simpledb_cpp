#pragma once

#include "simpledb/jdbc/StatementAdapter.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/jdbc/embedded/EmbeddedConnection.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/jdbc/embedded/EmbeddedResultSet.hpp"
#include <memory>
#include <string_view>

namespace simpledb::jdbc::embedded {

class EmbeddedStatement : public simpledb::jdbc::StatementAdapter {
public:
    explicit EmbeddedStatement(std::shared_ptr<EmbeddedConnection> conn, std::shared_ptr<plan::Planner> planner);
    ~EmbeddedStatement() = default;

    std::unique_ptr<::jdbc::ResultSet> executeQuery(std::string_view sql) override;
    int executeUpdate(std::string_view sql) override;
    void close() override;

private:
    std::shared_ptr<EmbeddedConnection> d_conn;
    std::shared_ptr<plan::Planner> d_planner;
};

} // namespace simpledb::jdbc::embedded
