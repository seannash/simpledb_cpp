#include "simpledb/server/SimpleDB.hpp"
#include "simpledb/tx/Transaction.hpp" 
#include "simpledb/tx/recovery/LogRecordBuilder.hpp"
#include <iostream>

void printLogRecords(std::shared_ptr<simpledb::log::LogManager> lm) {
    std::cout << "Printing log records" << std::endl;
    auto logIterator = lm->iterator();
    while (logIterator.hasNext()) {
        auto bytes = logIterator.next();
        auto record = simpledb::tx::recovery::LogRecordBuilder::build(bytes);
        std::cout << "Record: " << record->toString() << std::endl;
    }
    std::cout << "Done printing log records" << std::endl;
}
int main() {
    simpledb::server::SimpleDB simpledb("testdb", 4096, 10);
    auto fileManager = simpledb.fileManager();
    auto logManager = simpledb.logManager();
    auto bufferManager = simpledb.bufferManager();
    
    auto tx1 = std::make_shared<simpledb::tx::Transaction>(fileManager, logManager, bufferManager);
    simpledb::file::BlockId blk = simpledb::file::BlockId("testfile", 1);
    tx1->pin(blk);
    // Don't log initial values
    tx1->setInt(blk, 80, 1, false);
    tx1->setString(blk, 40, "one", false);
    tx1->commit();
    //printLogRecords(logManager);

    auto tx2 = std::make_shared<simpledb::tx::Transaction>(fileManager, logManager, bufferManager);
    tx2->pin(blk);
    int ival = tx2->getInt(blk, 80);
    std::string sval = tx2->getString(blk, 40);
    std::cout << "TX1:Starting ival: " << ival << ", sval: " << sval << std::endl;
    int newival = ival + 1;
    std::string newsval = sval + "!";
    printLogRecords(logManager);
    tx2->setInt(blk, 80, newival, true);
    printLogRecords(logManager);
    tx2->setString(blk, 40, newsval, true);
    tx2->commit();

    auto tx3 = std::make_shared<simpledb::tx::Transaction>(fileManager, logManager, bufferManager);
    tx3->pin(blk);
    ival = tx3->getInt(blk, 80);
    sval = tx3->getString(blk, 40);
    std::cout << "Starting TX2: ival: " << ival << ", sval: " << sval << std::endl;
    tx3->setInt(blk, 80, 9999, true);
    ival = tx3->getInt(blk, 80);
    std::cout << "pre-rollback ival: " << ival << std::endl;
    tx3->rollback();

    auto tx4 = std::make_shared<simpledb::tx::Transaction>(fileManager, logManager, bufferManager);
    tx4->pin(blk);
    ival = tx4->getInt(blk, 80);
    sval = tx4->getString(blk, 40);
    std::cout << "Starting TX3: ival: " << ival << ", sval: " << sval << std::endl;
    tx4->commit();

    return 0;
}