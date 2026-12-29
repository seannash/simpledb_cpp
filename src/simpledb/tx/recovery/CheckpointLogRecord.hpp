#pragma once

#include "simpledb/log/LogManager.hpp"
#include "simpledb/file/BlockId.hpp"
#include "simpledb/tx/recovery/LogRecord.hpp"
#include <span>
#include <iostream>
namespace simpledb::tx::recovery {

class   CheckpointLogRecord : public LogRecord {
public:
    virtual ~CheckpointLogRecord() noexcept override = default;
    CheckpointLogRecord();

    int op() const override;
    int txnum() const override;
    void undo(Transaction& tx) override;

    static int write_to_log(std::shared_ptr<simpledb::log::LogManager> lm, int txnum);

    std::string to_string() const override;

private:
    int d_txnum;
};

} // namespace simpledb::tx::recovery 