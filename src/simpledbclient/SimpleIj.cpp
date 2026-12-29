#include "simpledb/jdbc/embedded/EmbeddedDriver.hpp"
#include "jdbc/Connection.hpp"
#include "jdbc/Statement.hpp"
#include "jdbc/ResultSet.hpp"
#include "jdbc/MetaData.hpp"
#include "jdbc/SQLException.hpp"
#include <cstdio>
#include <iostream>
#include <print>
#include <string>
#include <string_view>
#include <memory>

// std::print does not flush before input is read, as std::cout does.
void prompt(std::string_view text) {
    std::print("{}", text);
    std::fflush(stdout);
}

void doQuery(::jdbc::Statement* stmt, const std::string& cmd) {
    try {
        auto rs = stmt->executeQuery(cmd);
        auto& md = rs->getMetaData();
        int numcols = md.getColumnCount();
        int totalwidth = 0;

        // print header
        for(int i=1; i<=numcols; i++) {
            std::string fldname = md.getColumnName(i);
            int width = md.getColumnDisplaySize(i);
            totalwidth += width;
            std::print("{:>{}}", fldname, width);
        }
        std::println("");
        for(int i=0; i<totalwidth; i++)
            std::print("-");
        std::println("");

        // print records
        while(rs->next()) {
            for (int i=1; i<=numcols; i++) {
                std::string fldname = md.getColumnName(i);
                auto fldtype = md.getColumnType(i);
                int width = md.getColumnDisplaySize(i);
                if (fldtype == ::jdbc::ColumnType::INT) {
                    int ival = rs->getInt(fldname);
                    std::print("{:>{}}", ival, width);
                }
                else {
                    std::string sval = rs->getString(fldname);
                    std::print("{:>{}}", sval, width);
                }
            }
            std::println("");
        }
    }
    catch (const ::jdbc::SQLException& e) {
        std::println("SQL Exception: {}", e.what());
    }
}

void doUpdate(::jdbc::Statement*stmt, const std::string& cmd) {
    try {
        int howmany = stmt->executeUpdate(cmd);
        std::println("{} records processed", howmany);
    }
    catch (const ::jdbc::SQLException& e) {
        std::println("SQL Exception: {}", e.what());
    }
}

int main(int argc, char* argv[]) {
    std::string connectStr;
    if (argc == 2) {
        connectStr = argv[1];
    } else {
        prompt("Connect> ");
        std::getline(std::cin, connectStr);
    }

    std::unique_ptr<::jdbc::Driver> d;
    d = std::make_unique<simpledb::jdbc::embedded::EmbeddedDriver>();

    try {
        auto conn = d->connect(connectStr, {});
        auto stmt = conn->createStatement();

        prompt("\nSQL> ");
        std::string cmd;
        while (std::getline(std::cin, cmd)) {
            // Trim whitespace
            cmd.erase(0, cmd.find_first_not_of(" \t\r\n"));
            cmd.erase(cmd.find_last_not_of(" \t\r\n") + 1);

            if (cmd.empty()) {
                prompt("\nSQL> ");
                continue;
            }

            if (cmd == "exit") {
                break;
            }
            else if (cmd.substr(0, 6) == "select") {
                doQuery(stmt.get(), cmd);
            }
            else {
                doUpdate(stmt.get(), cmd);
            }
            prompt("\nSQL> ");
        }
    }
    catch (const ::jdbc::SQLException& e) {
        std::println(stderr, "{}", e.what());
    }

    return 0;
}
