#include "simpledb/buffer/BufferManager.hpp"
#include "simpledb/file/BlockId.hpp"
#include "simpledb/file/FileManager.hpp"
#include "simpledb/log/LogManager.hpp"
#include "simpledb/testutil/TempDir.hpp"

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <future>
#include <memory>

using namespace simpledb;
using namespace std::chrono_literals;

namespace {

// A buffer manager with two buffers over a file of three blocks.
class Fixture {
public:
    explicit Fixture(std::chrono::milliseconds maxWait)
        : d_fileManager(std::make_shared<file::FileManager>(d_dir.path(), 400))
        , d_logManager(std::make_shared<log::LogManager>(d_fileManager, "logfile"))
        , d_bufferManager(d_fileManager, d_logManager, 2, maxWait) {
        for (int i = 0; i < 3; i++) {
            d_fileManager->append("data");
        }
    }

    buffer::BufferManager& bufferManager() { return d_bufferManager; }
    file::BlockId block(int n) const { return file::BlockId("data", n); }

private:
    testutil::TempDir d_dir;
    std::shared_ptr<file::FileManager> d_fileManager;
    std::shared_ptr<log::LogManager> d_logManager;
    buffer::BufferManager d_bufferManager;
};

} // namespace

TEST_CASE("pin gives up when no buffer is freed in time", "[buffer]") {
    Fixture f(100ms);
    auto& bm = f.bufferManager();
    bm.pin(f.block(0));
    bm.pin(f.block(1));
    REQUIRE(bm.available() == 0);

    const auto start = std::chrono::steady_clock::now();
    REQUIRE_THROWS_AS(bm.pin(f.block(2)), buffer::BufferAbortException);
    CHECK(std::chrono::steady_clock::now() - start >= 100ms);

    // A block that already has a buffer can still be pinned.
    CHECK(bm.pin(f.block(1))->block() == f.block(1));
}

TEST_CASE("pin waits for another thread to unpin a buffer", "[buffer]") {
    Fixture f(5s);
    auto& bm = f.bufferManager();
    auto first = bm.pin(f.block(0));
    bm.pin(f.block(1));

    auto waiter = std::async(std::launch::async, [&] { return bm.pin(f.block(2))->block(); });
    CHECK(waiter.wait_for(100ms) == std::future_status::timeout);

    bm.unpin(*first);
    REQUIRE(waiter.wait_for(2s) == std::future_status::ready);
    CHECK(waiter.get() == f.block(2));
}
