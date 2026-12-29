#include "simpledb/tx/recovery/CheckpointLogRecord.hpp"
#include <cstring>
#include <stdexcept>
#include <vector>

namespace simpledb::tx::recovery {

CheckpointLogRecord::CheckpointLogRecord() {}

int CheckpointLogRecord::op() const {
    return CHECKPOINT;
}

int CheckpointLogRecord::txnum() const {
    return -1;  // Checkpoint records don't have a transaction number
}

void CheckpointLogRecord::undo(Transaction& tx) {
}

int CheckpointLogRecord::writeToLog(std::shared_ptr<simpledb::log::LogManager> lm, int /*txnum*/) {
    // A checkpoint record holds only its operation code.
    std::vector<char> data(sizeof(int), 0);
    const int op = CHECKPOINT;
    std::memcpy(data.data(), &op, sizeof(int));
    return lm->append(data);
}

std::string CheckpointLogRecord::toString() const {
    return "<CHECKPOINT>";
}

} // namespace simpledb::tx::recovery 