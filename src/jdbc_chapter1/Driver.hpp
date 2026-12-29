#pragma once

#include <memory>
#include <string_view>
#include "Connection.hpp"
#include "Properties.hpp"

namespace simpledb::jdbc {

class Driver {
public:
    virtual ~Driver() = default;
    virtual std::unique_ptr<Connection> getConnection(std::string_view url, Properties& props) = 0;
    virtual bool supports(std::string_view url) = 0;
};

} // namespace simpledb::jdbc 