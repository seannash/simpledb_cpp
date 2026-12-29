#include "simpledb/server/SimpleDB.hpp"

#include "simpledb/plan/Planner.hpp"
#include <print>

using namespace simpledb;

int main() {
    auto db = std::make_shared<simpledb::server::SimpleDB>("studentdb");
    auto planner = db->planner();
    auto tx = db->newTx();

    std::println("Part -1: Create a table");
    std::string createTable = "create table student (sname varchar(20), gradeyear int, majorid int)";
    planner->executeUpdate(createTable, *tx);

    {
    
        std::println("Part 0: Add some records");
        std::string insert = "insert into student (sname, gradeyear, majorid) values ('John', 2025, 25)";
        planner->executeUpdate(insert, *tx);
        insert = "insert into student (sname, gradeyear, majorid) values ('Jane', 2024, 30)";
        planner->executeUpdate(insert, *tx);
        insert = "insert into student (sname, gradeyear, majorid) values ('Jim', 2023, 30)";
        planner->executeUpdate(insert, *tx);
    }
    {
        std::println("Part 1: Process a query");
        //std::string query = "SELECT sname, gradeyear FROM student";
        std::string query = "SELECT sname, gradeyear FROM student WHERE majorid = 30";
        auto p = planner->createQueryPlan(query, *tx);
        auto s = p->open();
        while (s->next()) {
            std::println("{} {}", s->getString("sname"), s->getInt("gradeyear"));
        }
        s->close();
    }

    {
        std::println("Part 2: Process an update");
        std::string cmd = "delete from student where MajorId = 30";
        int numAffected = planner->executeUpdate(cmd, *tx);
        std::println("Number of affected records: {}", numAffected);
    }
    {
        std::println("Part 3: Display all records");
        std::string query = "SELECT sname, gradeyear FROM student";
        auto p = planner->createQueryPlan(query, *tx);
        auto s = p->open();
        while (s->next()) {
            std::println("{} {}", s->getString("sname"), s->getInt("gradeyear"));
        }
        s->close();
    }
}
