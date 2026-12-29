
#include "simpledb/jdbc/embedded/EmbeddedDriver.hpp"

#include <cstdio>
#include <print>

int main() {
    simpledb::jdbc::embedded::EmbeddedDriver driver;
    auto conn = driver.connect("test", {});
    auto stmt = conn->createStatement();
    try {
        stmt->executeUpdate("create table test (sname varchar(20))");
        stmt->executeUpdate("insert into test (sname) values ('John')");
        stmt->executeUpdate("insert into test (sname) values ('Jane')");
        stmt->executeUpdate("insert into test (sname) values ('Jim')");
        auto rs = stmt->executeQuery("select sname from test");
        while (rs->next()) {
            std::println("{}", rs->getString("sname"));
        }
    } catch (const ::jdbc::SQLException& e) {
        std::println(stderr, "{}", e.what());
    }
    return 0;
}
