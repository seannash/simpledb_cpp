#include "simpledb/record/RID.hpp"

namespace simpledb::record {

RID::RID(int blockNumber, int slot)
    : d_blockNumber(blockNumber)
    , d_slot(slot) {
}

int RID::blockNumber() const {
    return d_blockNumber;
}

int RID::slot() const {
    return d_slot;
}

} // namespace simpledb::record
