#pragma once

#include <string>
#include <string_view>
#include <map>
#include <memory>
#include <mutex>

#include "BlockId.hpp"
#include "Page.hpp"

namespace simpledb::file {

class FileManager {
public:
    FileManager(std::string_view dirname, int blockSize);
    ~FileManager();

    FileManager(const FileManager&) = delete;
    FileManager& operator=(const FileManager&) = delete;

    void read(const BlockId& blockId, Page* page);
    void write(const BlockId& blockId, Page* page);
    BlockId append(std::string filename);

    unsigned int length(std::string fileName);

    bool isNew() const;

    int blockSize() const;


private:
    std::mutex d_mutex;
    std::string d_dirname;
    int d_blockSize;
    bool d_isNew;
    // Open file descriptors by file name. Files are opened for synchronous
    // writes, so a write has reached the disk by the time it returns.
    std::map<std::string, int> d_openFiles;

    int getFile(const std::string& fileName);
    unsigned int lengthOf(const std::string& fileName);
    void writeBlock(int fd, long blockNumber, const char* data, const std::string& what);
};

} // namespace simpledb::file
