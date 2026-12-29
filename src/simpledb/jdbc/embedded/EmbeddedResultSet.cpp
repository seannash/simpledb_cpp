#include "EmbeddedResultSet.hpp"
#include "jdbc/SQLException.hpp"
#include "EmbeddedMetadata.hpp"

#include <algorithm>
#include <cctype>

namespace simpledb::jdbc::embedded {

namespace {

// Field names are stored in lower case by the lexer, so lower them here to
// keep JDBC lookups case-insensitive.
std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

} // namespace

EmbeddedResultSet::EmbeddedResultSet(
    std::shared_ptr<plan::Plan> plan,
    std::shared_ptr<EmbeddedConnection> conn,
    std::shared_ptr<tx::Transaction> tx)
    : d_conn(std::move(conn))
    , d_tx(std::move(tx))
    , d_plan(std::move(plan))
    , d_scan(d_plan->open())
    , d_metaData(d_plan->schema()) {
}

bool EmbeddedResultSet::next() {
    try {
        return d_scan->next();
    } catch (const std::exception& e) {
        d_conn->rollback();
        throw ::jdbc::SQLException(e.what());
    }
}

std::string EmbeddedResultSet::getString(const std::string& fldname) {
    try {
        return d_scan->getString(toLower(fldname));
    } catch (const std::exception& e) {
        d_conn->rollback();
        throw ::jdbc::SQLException(e.what());
    }
}

int EmbeddedResultSet::getInt(const std::string& fldname) {
    try {
        return d_scan->getInt(toLower(fldname));
    } catch (const std::exception& e) {
        d_conn->rollback();
        throw ::jdbc::SQLException(e.what());
    }
}

void EmbeddedResultSet::close() {
    d_scan->close();
    d_conn->commit();
}

const ::jdbc::MetaData& EmbeddedResultSet::getMetaData() {
    return d_metaData;
}

} // namespace simpledb::jdbc::embedded 
