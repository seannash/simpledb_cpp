#pragma once

#include <string_view>

namespace simpledb::metadata {


class StatInfo {
public:
    StatInfo(int numBlocks, int numRecords);
    ~StatInfo() = default;

    int blocksAccessed() const;
    int recordsOutput() const;
    int distinctValues(std::string_view field) const;

private:
    int d_numBlocks;
    int d_numRecords;
};

} // namespace simpledb::metadata