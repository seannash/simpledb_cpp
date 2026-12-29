#include "simpledb/jdbc/embedded/EmbeddedDriver.hpp"
#include "jdbc/Connection.hpp"
#include "jdbc/Statement.hpp"
#include "jdbc/ResultSet.hpp"
#include "jdbc/SQLException.hpp"
#include <cstdio>
#include <print>
#include <memory>
#include <string>

int main() {
    std::string url = "studentdb";
    std::string qry = "select SName, DName "
                     "from DEPT, STUDENT "
                     "where MajorId = DId";

    auto d = std::make_unique<simpledb::jdbc::embedded::EmbeddedDriver>();
    try {
        auto conn = d->connect(url, {});
        auto stmt = conn->createStatement();

        std::println("Name\tMajor");
        auto rs = stmt->executeQuery(qry);
        while (rs->next()) {
            std::string sname = rs->getString("SName");
            std::string dname = rs->getString("DName");
            std::println("{}\t{}", sname, dname);
        }
        rs->close();
    }
    catch (const ::jdbc::SQLException& e) {
        std::println(stderr, "{}", e.what());
        return 1;
    }

    return 0;
}
