#include "simpledb/jdbc/embedded/EmbeddedDriver.hpp"
#include "jdbc/Connection.hpp"
#include "jdbc/Statement.hpp"
#include "jdbc/ResultSet.hpp"
#include "jdbc/SQLException.hpp"
#include <cstdio>
#include <iostream>
#include <print>
#include <memory>
#include <string>

int main() {
    std::print("Enter a department name: ");
    std::fflush(stdout);
    std::string major;
    std::getline(std::cin, major);

    std::println("Here are the {} majors", major);
    std::println("Name\tGradYear");

    std::string url = "studentdb";
    std::string qry = "select sname, gradyear "
                      "from student, dept "
                      "where did = majorid "
                      "and dname = '" + major + "'";

    auto d = std::make_unique<simpledb::jdbc::embedded::EmbeddedDriver>();
    try {
        auto conn = d->connect(url, {});
        auto stmt = conn->createStatement();
        auto rs = stmt->executeQuery(qry);

        while (rs->next()) {
            std::string sname = rs->getString("sname");
            int gradyear = rs->getInt("gradyear");
            std::println("{}\t{}", sname, gradyear);
        }
    }
    catch (const ::jdbc::SQLException& e) {
        std::println(stderr, "{}", e.what());
        return 1;
    }
    catch (const std::exception& e) {
        std::println(stderr, "{}", e.what());
        return 1;
    }

    return 0;
}
