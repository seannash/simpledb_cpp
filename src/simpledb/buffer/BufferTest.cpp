#include "simpledb/buffer/BufferManager.hpp"
#include "simpledb/file/FileManager.hpp"
#include "simpledb/log/LogManager.hpp"

#include <iostream>

int main() {
    auto fileManager = std::make_shared<simpledb::file::FileManager>("test.txt", 4096);
    auto logManager = std::make_shared<simpledb::log::LogManager>(fileManager, "log.txt");
    auto bufferManager = std::make_shared<simpledb::buffer::BufferManager>(fileManager, logManager, 10);

    auto buff1 = bufferManager->pin(simpledb::file::BlockId("test.txt", 1));
    simpledb::file::Page& p = buff1->contents();
    int n = p.getInt(80);
    std::cout << "The original value is " << n << std::endl;
    p.setInt(80, n+1);
    buff1->setModified(1, 0);
    std::cout << "The new value is " << n+1 << std::endl;
    bufferManager->unpin(*buff1);
    auto buff2 = bufferManager->pin(simpledb::file::BlockId("test.txt", 2));
    auto buff3 = bufferManager->pin(simpledb::file::BlockId("test.txt", 3));
    auto buff4 = bufferManager->pin(simpledb::file::BlockId("test.txt", 4));

    bufferManager->unpin(*buff2);
    buff2 = bufferManager->pin(simpledb::file::BlockId("test.txt", 1));
    simpledb::file::Page& p2 = buff2->contents();
    std::cout << "The new value is now " << p2.getInt(80) << std::endl;
    p2.setInt(80, 9999);
    buff2->setModified(1, 0);
    bufferManager->unpin(*buff2);
}