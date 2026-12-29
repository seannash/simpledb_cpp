#include "simpledb/tx/Transaction.hpp"
#include "simpledb/plan/Plan.hpp"
#include "simpledb/plan/Planner.hpp"
#include "simpledb/query/Scan.hpp"
#include "simpledb/server/SimpleDB.hpp"
#include <cstdio>
#include <print>
#include <string>
#include <memory>

int main() {
    try {
        // analogous to the driver
        simpledb::server::SimpleDB db("studentdb");

        // analogous to the connection
        auto tx = db.newTx();
        auto planner = db.planner();
        
        // analogous to the statement
        std::string qry = "select SName, DName "
                "from DEPT, STUDENT "
                "where MajorId = DId";
        auto p = planner->createQueryPlan(qry, *tx);
        
        // analogous to the result set
        auto s = p->open();
        
        std::println("Name\tMajor");
        while (s->next()) {
            std::string sname = s->getString("sname"); //SimpleDB stores field names
            std::string dname = s->getString("dname"); //in lower case
            std::println("{}\t{}", sname, dname);
        }
        s->close();
        tx->commit();
    }
    catch(const std::exception& e) {
        std::println(stderr, "{}", e.what());
    }
    return 0;
}
