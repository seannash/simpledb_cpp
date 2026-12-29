#include <cstdint>
#include <cstring>
#include <iostream>
#include <memory>
#include <span>
#include <string>
#include <vector>

#include "simpledb/file/FileManager.hpp"
#include "simpledb/log/LogManager.hpp"
#include "simpledb/file/Page.hpp"

std::vector<char> createLogRecord(const std::string& recName, std::int32_t recNum) {
    std::vector<char> rec;
    int stringSize = recName.size();
    rec.insert(rec.end(), recName.begin(), recName.end());
    const char* num = reinterpret_cast<const char*>(&recNum);
    rec.insert(rec.end(), num, num + sizeof(recNum));
    return rec;
}

void createRecords(std::shared_ptr<simpledb::log::LogManager> logManager, int start, int end) {
    std::cout << "Creating records " << start << " to " << end << std::endl;
    for (int i = start; i < end; i++) {
        std::string recName = "record " + std::to_string(i);
        auto rec = createLogRecord(recName, i+100);
        int lsn = logManager->append(rec);
        std::cout << "LSN: " << lsn << std::endl;
    }
}

void printLogRecord(const std::span<char>& rec) {
    if (rec.size() == 0) {
        std::cout << "Empty record" << std::endl;
        return;
    }
    std::string message(rec.begin(), rec.end()-sizeof(int));
    int recNum = 0;
    std::memcpy(&recNum, rec.data() + rec.size() - sizeof(int), sizeof(int));
    std::cout << "Record (" << rec.size() <<"):" << message << " " << recNum << std::endl;
    
}

void printLogRecords(std::shared_ptr<simpledb::log::LogManager> logManager) {
    std::cout << "Printing log records" << std::endl;
    auto logIterator = logManager->iterator();
    int cnt = 0;
    while (logIterator.hasNext()) {
        auto rec = logIterator.next();
        printLogRecord(rec);
        cnt++;
    }
    std::cout << "Total records: " << cnt << std::endl;
}


int main() {
    auto fileManager = std::make_shared<simpledb::file::FileManager>("tmp", 4096);
    auto logManager = std::make_shared<simpledb::log::LogManager>(fileManager, "log.txt");
    createRecords(logManager, 1, 35);
    logManager->flush();
    printLogRecords(logManager);
}



