#include "simpledb/metadata/StatInfo.hpp"

namespace simpledb::metadata {

StatInfo::StatInfo(int numBlocks, int numRecords)
: d_numBlocks(numBlocks), d_numRecords(numRecords) {}

int StatInfo::blocksAccessed() const {
    return d_numBlocks;
}

int StatInfo::recordsOutput() const {
    return d_numRecords;
}

int StatInfo::distinctValues(std::string_view field) const {
    return 1 + (d_numRecords / 3); // TODO: Not accurate
}

} // namespace simpledb::metadata