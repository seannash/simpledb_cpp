#pragma once

#include <filesystem>
#include <random>
#include <string>

namespace simpledb::testutil {

// A unique database path that does not exist yet and is removed afterwards.
class TempDir {
public:
    TempDir()
        : d_path(std::filesystem::temp_directory_path()
                 / ("simpledb-test-" + std::to_string(std::random_device{}())
                    + "-" + std::to_string(std::random_device{}()))) {
    }

    ~TempDir() {
        std::error_code ec;
        std::filesystem::remove_all(d_path, ec);
    }

    TempDir(const TempDir&) = delete;
    TempDir& operator=(const TempDir&) = delete;

    std::string path() const { return d_path.string(); }

private:
    std::filesystem::path d_path;
};

} // namespace simpledb::testutil
