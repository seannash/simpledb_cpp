#pragma once

#include "simpledb/tx/recovery/LogRecord.hpp"
#include <span>
#include "simpledb/log/LogManager.hpp"
#include "simpledb/file/BlockId.hpp"

namespace simpledb::tx::recovery {

class  SetIntLogRecord : public LogRecord {
public:
    virtual ~SetIntLogRecord() noexcept override = default;
    explicit SetIntLogRecord(std::span<char> bytes);
    int op() const override;
    int txnum() const override;
    void undo(Transaction& tx) override;
    std::string to_string() const override;
    static int write_to_log(std::shared_ptr<simpledb::log::LogManager> lm, int txnum, simpledb::file::BlockId blk, int offset, int val);

private:
    int d_txnum;
    int d_blocknum;
    int d_offset;
    int d_val;
    simpledb::file::BlockId d_blk;
};

} // namespace simpledb::tx::recovery 