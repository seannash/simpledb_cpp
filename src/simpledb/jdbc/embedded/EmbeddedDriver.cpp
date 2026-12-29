#include "EmbeddedDriver.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/jdbc/embedded/EmbeddedConnection.hpp"
#include "simpledb/jdbc/ConnectionAdapter.hpp"
#include <string_view>

namespace simpledb::jdbc::embedded {

bool EmbeddedDriver::acceptsURL(std::string_view url) {
    return true;
}

std::shared_ptr<::jdbc::Connection> EmbeddedDriver::connect(const std::string_view url, const std::map<std::string, std::string>& info) {
    constexpr std::string_view prefix = "jdbc:simpledb:";
    auto dbname = url.starts_with(prefix) ? url.substr(prefix.size()) : url;
    auto db = std::make_unique<server::SimpleDB>(dbname);
    return std::make_shared<simpledb::jdbc::embedded::EmbeddedConnection>(std::move(db));
}

} // namespace simpledb::jdbc::embedded
