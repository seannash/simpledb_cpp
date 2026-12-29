#include "FileManager.hpp"

#include <algorithm>
#include <filesystem>
#include <cerrno>
#include <cstring>
#include <stdexcept>

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
namespace simpledb::file {

FileManager::FileManager(std::string_view dirname, int blockSize)
: d_mutex(), d_dirname(dirname), d_blockSize(blockSize), d_isNew(false) {
    if (!std::filesystem::exists(d_dirname)) {
        std::filesystem::create_directories(d_dirname);
        d_isNew = true;
    }
    for (const auto& entry : std::filesystem::recursive_directory_iterator(d_dirname)) {
        if (entry.is_regular_file()) {
            const auto& path = entry.path();
            const auto& filename = path.filename().string();
            
            if (filename.starts_with("temp_")) {
                std::filesystem::remove(path);
            }
        }
    }
}

FileManager::~FileManager() {
    for (auto& file : d_openFiles) {
        ::close(file.second);
    }
}

void FileManager::read(const BlockId& blockId, Page* page) {
    std::lock_guard guard(d_mutex);
    int fd = getFile(blockId.fileName());
    char* data = page->contents()->data();
    const off_t start = static_cast<off_t>(blockId.number()) * d_blockSize;
    int count = 0;
    while (count < d_blockSize) {
        ssize_t n = ::pread(fd, data + count, d_blockSize - count, start + count);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            throw std::runtime_error("FileManager::read: cannot read block " + blockId.toString()
                                     + ": " + std::strerror(errno));
        }
        if (n == 0) {
            break;  // end of file
        }
        count += static_cast<int>(n);
    }
    // A block at or beyond the end of the file has not been written yet;
    // treat the missing bytes as zeros.
    std::fill(data + count, data + d_blockSize, 0);
}

void FileManager::write(const BlockId& blockId, Page* page) {
    std::lock_guard guard(d_mutex);
    int fd = getFile(blockId.fileName());
    writeBlock(fd, blockId.number(), page->contents()->data(),
               "FileManager::write: cannot write block " + blockId.toString());
}

BlockId FileManager::append(std::string filename) {
    std::lock_guard guard(d_mutex);
    int newBlockNumber = lengthOf(filename);
    BlockId blkId{filename, newBlockNumber};
    std::vector<char> buffer(d_blockSize, 0);
    writeBlock(getFile(filename), newBlockNumber, buffer.data(),
               "FileManager::append: cannot extend " + filename);
    return blkId;
}

unsigned int FileManager::length(std::string fileName) {
    std::lock_guard guard(d_mutex);
    return lengthOf(fileName);
}

bool FileManager::isNew() const {
    return d_isNew;
}   

int FileManager::blockSize() const {
    return d_blockSize;
}

unsigned int FileManager::lengthOf(const std::string& fileName) {
    struct stat st;
    if (::fstat(getFile(fileName), &st) != 0) {
        throw std::runtime_error("FileManager::length: cannot stat " + fileName
                                 + ": " + std::strerror(errno));
    }
    return static_cast<unsigned int>(st.st_size / d_blockSize);
}

void FileManager::writeBlock(int fd, long blockNumber, const char* data, const std::string& what) {
    const off_t start = static_cast<off_t>(blockNumber) * d_blockSize;
    int count = 0;
    while (count < d_blockSize) {
        ssize_t n = ::pwrite(fd, data + count, d_blockSize - count, start + count);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            throw std::runtime_error(what + ": " + std::strerror(errno));
        }
        count += static_cast<int>(n);
    }
}

int FileManager::getFile(const std::string& fileName) {
    auto iter = d_openFiles.find(fileName);
    if (iter != d_openFiles.end()) {
        return iter->second;
    }
    auto fullFileName = d_dirname + "/" + fileName;
    // O_SYNC matches the "rws" mode the book opens its files with: each write
    // is on disk, data and metadata, before the call returns.
    int fd = ::open(fullFileName.c_str(), O_RDWR | O_CREAT | O_SYNC, 0644);
    if (fd < 0) {
        throw std::runtime_error("FileManager::getFile: cannot open " + fullFileName
                                 + ": " + std::strerror(errno));
    }
    d_openFiles.insert({fileName, fd});
    return fd;
}

}
