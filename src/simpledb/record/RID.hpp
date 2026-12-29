#pragma once

namespace simpledb::record {

class RID {
public:
    RID() = default;
    RID(int blockNumber, int slot);
    int blockNumber() const;
    int slot() const;

    bool operator==(const RID& other) const = default;

private:
    int d_blockNumber;
    int d_slot;
};

} // namespace simpledb::record
