#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/tx/Transaction.hpp" 
#include "simpledb/tx/recovery/LogRecordBuilder.hpp"
#include <iostream>

int main() {
    simpledb::server::SimpleDB simpledb("testdb", 4096, 10);
    auto fileManager = simpledb.fileManager();
    auto logManager = simpledb.logManager();
    auto bufferManager = simpledb.bufferManager();


    auto tx2 = std::make_shared<simpledb::tx::Transaction>(fileManager, logManager, bufferManager);
    simpledb::file::BlockId blk = simpledb::file::BlockId("testfile", 1);
    tx2->pin(blk);
    int ival = tx2->getInt(blk, 80);
    std::string sval = tx2->getString(blk, 40);
    std::cout << "TX1:Starting ival: " << ival << ", sval: " << sval << std::endl;
    int newival = ival + 1;
    std::string newsval = "new_string";
    std::string newsval2 = "new_string2";
    tx2->setInt(blk, 80, newival, true);
    tx2->setString(blk, 40, newsval, true);
    tx2->setString(blk, 40, newsval2, true);
    tx2->rollback();

    auto tx3 = std::make_shared<simpledb::tx::Transaction>(fileManager, logManager, bufferManager);
    blk = simpledb::file::BlockId("testfile", 1);
    tx2->pin(blk);
    ival = tx2->getInt(blk, 80);
    sval = tx2->getString(blk, 40);
    std::cout << "TX1:Starting ival: " << ival << ", sval: " << sval << std::endl;
    tx3->commit();

    std::cout << "Printing log records" << std::endl;
    auto logIterator = logManager->iterator();
    while (logIterator.hasNext()) {
        auto bytes = logIterator.next();
        auto record = simpledb::tx::recovery::LogRecordBuilder::build(bytes);
        std::cout << "Record: " << record->toString() << std::endl;
    }

    return 0;
}