#include "FileManager.hpp"
#include "simpledb/testutil/TempDir.hpp"

#include <catch2/catch_test_macros.hpp>
#include <filesystem>
namespace simpledb::file {

TEST_CASE("FileManager", "[file_manager]") {
    testutil::TempDir dir;
    FileManager fileManager(dir.path(), 4096);
    BlockId blockId = fileManager.append("test.txt");
    REQUIRE(blockId.fileName() == "test.txt");
    REQUIRE(blockId.number() == 0);
    REQUIRE(std::filesystem::exists(dir.path() + "/test.txt"));

    Page page(4096);
    page.setInt(50, 42);
    fileManager.write(blockId, &page);

    Page page2(4096);
    fileManager.read(blockId, &page2);
    REQUIRE(page2.getInt(50) == 42);
}

TEST_CASE("FileManager keeps a block written beyond the end of the file", "[file_manager]") {
    testutil::TempDir dir;
    FileManager fileManager(dir.path(), 400);
    BlockId blockId("sparse.tbl", 3);

    // Reading a block that does not exist yet gives zeros, not stale data.
    Page page(400);
    page.setInt(80, 7);
    fileManager.read(blockId, &page);
    REQUIRE(page.getInt(80) == 0);

    page.setInt(80, 42);
    fileManager.write(blockId, &page);
    REQUIRE(fileManager.length("sparse.tbl") == 4);

    Page page2(400);
    fileManager.read(blockId, &page2);
    REQUIRE(page2.getInt(80) == 42);

    // The file is still usable afterwards.
    BlockId appended = fileManager.append("sparse.tbl");
    REQUIRE(appended.number() == 4);
}

} // namespace simpledb::file