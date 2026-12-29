#include "FileManager.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>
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
        file.second->close();
    }
}

void FileManager::read(const BlockId& blockId, Page* page) {
    std::lock_guard guard(d_mutex);
    auto file = getFile(blockId.fileName());
    char* data = page->contents()->data();
    file->seekg(blockId.number() * d_blockSize);
    file->read(data, d_blockSize);
    if (file->bad()) {
        throw std::runtime_error("FileManager::read: cannot read block " + blockId.toString());
    }
    // A block at or beyond the end of the file has not been written yet. The
    // short read leaves the stream in a failed state, which would silently
    // turn every later read and write on this file into a no-op, so clear it
    // and treat the missing bytes as zeros.
    const std::streamsize count = file->gcount();
    if (count < d_blockSize) {
        std::fill(data + count, data + d_blockSize, 0);
        file->clear();
    }
}

void FileManager::write(const BlockId& blockId, Page* page) {
    std::lock_guard guard(d_mutex);
    auto file = getFile(blockId.fileName());
    file->seekp(blockId.number() * d_blockSize);
    file->write(page->contents()->data(), d_blockSize);
    file->flush();
    if (!file->good()) {
        throw std::runtime_error("FileManager::write: cannot write block " + blockId.toString());
    }
}

BlockId FileManager::append(std::string filename) {
    std::lock_guard guard(d_mutex);
    int newBlockNumber = length(filename);
    BlockId blkId{filename, newBlockNumber};
    std::vector<char> buffer(d_blockSize, 0);
    auto file = getFile(filename);
    if (!file->good()) {
        throw std::runtime_error("FileManager::append: file is not good");
    }
    file->seekp(0, std::ios::end);
    file->write(buffer.data(), d_blockSize);
    file->flush();
    if (!file->good()) {
        throw std::runtime_error("FileManager::append: cannot extend " + filename);
    }
    return blkId;
}

unsigned int FileManager::length(std::string fileName) {
    auto file = getFile(fileName);
    file->seekg(0, std::ios::end);
    return file->tellg() / d_blockSize;
}   

bool FileManager::isNew() const {
    return d_isNew;
}   

int FileManager::blockSize() const {
    return d_blockSize;
}

std::shared_ptr<std::fstream> FileManager::getFile(std::string fileName) {
    auto iter = d_openFiles.find(fileName);
    if (iter != d_openFiles.end()) {
        return iter->second;
    }
    auto fullFileName = d_dirname + "/" + fileName;
    if (!std::filesystem::exists(fullFileName)) {
        std::ofstream file(fullFileName);
        file.close();
    }
    auto file = std::make_shared<std::fstream>(fullFileName, std::fstream::in | std::fstream::out);
    if (!file->good()) {
        throw std::runtime_error("FileManager::getFile: file is not good");
    }
    d_openFiles.insert({fileName, file});
    return file;
}

}
