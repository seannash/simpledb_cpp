#include "simpledb/jdbc/embedded/EmbeddedDriver.hpp"
#include "jdbc/Connection.hpp"
#include "jdbc/Statement.hpp"
#include "jdbc/SQLException.hpp"
#include <cstdio>
#include <print>
#include <memory>

int main() {
    auto d = std::make_unique<simpledb::jdbc::embedded::EmbeddedDriver>();
    std::string url = "jdbc:simpledb:studentdb";

    try {
        auto conn = d->connect(url, {});
        auto stmt = conn->createStatement();

        std::string cmd = "update STUDENT "
                         "set MajorId=30 "
                         "where SName = 'amy'";
        stmt->executeUpdate(cmd);
        std::println("Amy is now a drama major.");
    }
    catch (const ::jdbc::SQLException& e) {
        std::println(stderr, "{}", e.what());
        return 1;
    }

    return 0;
}
