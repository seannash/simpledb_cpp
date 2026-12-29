#include "simpledb/log/LogManager.hpp"
#include "simpledb/file/FileManager.hpp"
#include "simpledb/testutil/TempDir.hpp"

#include <catch2/catch_test_macros.hpp>

#include <cstring>
#include <memory>
#include <set>
#include <thread>
#include <vector>

using namespace simpledb;

TEST_CASE("Log records appended from several threads are all kept", "[log]") {
    constexpr int THREADS = 8;
    constexpr int PER_THREAD = 500;
    testutil::TempDir dir;
    auto fileManager = std::make_shared<file::FileManager>(dir.path(), 400);
    log::LogManager logManager(fileManager, "logfile");

    std::vector<std::vector<int>> lsns(THREADS);
    std::vector<std::thread> threads;
    for (int t = 0; t < THREADS; t++) {
        threads.emplace_back([&, t] {
            for (int i = 0; i < PER_THREAD; i++) {
                int value = t * PER_THREAD + i;
                std::vector<char> record(sizeof(int));
                std::memcpy(record.data(), &value, sizeof(int));
                int lsn = logManager.append(record);
                lsns[t].push_back(lsn);
                if (i % 50 == 0) {
                    logManager.flush(lsn);
                }
            }
        });
    }
    for (auto& thread : threads) {
        thread.join();
    }

    // Every append got its own LSN.
    std::set<int> distinctLsns;
    for (const auto& perThread : lsns) {
        distinctLsns.insert(perThread.begin(), perThread.end());
    }
    CHECK(distinctLsns.size() == THREADS * PER_THREAD);

    // Every record can be read back exactly once.
    std::set<int> values;
    int count = 0;
    auto it = logManager.iterator();
    while (count <= THREADS * PER_THREAD && it.hasNext()) {
        auto record = it.next();
        REQUIRE(record.size() == sizeof(int));
        int value;
        std::memcpy(&value, record.data(), sizeof(int));
        values.insert(value);
        count++;
    }
    CHECK(count == THREADS * PER_THREAD);
    CHECK(values.size() == THREADS * PER_THREAD);
}
