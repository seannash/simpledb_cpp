#include "simpledb/tx/recovery/RecoveryManager.hpp"
#include "simpledb/tx/Transaction.hpp"
#include "simpledb/tx/recovery/StartLogRecord.hpp"
#include "simpledb/tx/recovery/CommitLogRecord.hpp"
#include "simpledb/tx/recovery/RollbackLogRecord.hpp"
#include "simpledb/tx/recovery/SetIntLogRecord.hpp"
#include "simpledb/tx/recovery/SetStringLogRecord.hpp"
#include "simpledb/tx/recovery/CheckpointLogRecord.hpp"
#include "simpledb/buffer/Buffer.hpp"
#include "simpledb/file/BlockId.hpp"
#include "simpledb/log/LogIterator.hpp"
#include "simpledb/tx/recovery/LogRecordBuilder.hpp"
#include <algorithm>
namespace simpledb::tx::recovery {

RecoveryManager::RecoveryManager(
    Transaction* tx,
    int txnum,
    std::shared_ptr<simpledb::log::LogManager> lm,
    std::shared_ptr<simpledb::buffer::BufferManager> bm)
    : d_tx(tx)
    , d_txnum(txnum)
    , d_lm(lm)
    , d_bm(bm)
{
    int lsn =StartLogRecord::writeToLog(lm, txnum);
    d_lm->flush(lsn);
}

void RecoveryManager::commit() {
    d_bm->flushAll(d_txnum);
    int lsn = CommitLogRecord::writeToLog(d_lm, d_txnum);
    d_lm->flush(lsn);
}

void RecoveryManager::rollback() {
    doRollback();
    d_bm->flushAll(d_txnum);
    int lsn = RollbackLogRecord::writeToLog(d_lm, d_txnum);
    d_lm->flush(lsn);
}

void RecoveryManager::recover() {
    doRecover();
    d_bm->flushAll(d_txnum);
    int lsn = CheckpointLogRecord::writeToLog(d_lm, d_txnum);
    d_lm->flush(lsn);
}

int RecoveryManager::setInt(simpledb::buffer::Buffer &buf, int offset, int val) {
    int oldval = buf.contents().getInt(offset);
    simpledb::file::BlockId blk = buf.block();
    return SetIntLogRecord::writeToLog(d_lm, d_txnum, blk, offset, oldval);
}

int RecoveryManager::setString(simpledb::buffer::Buffer &buf, int offset, const std::string &val) {
    std::string oldval = buf.contents().getString(offset);
    simpledb::file::BlockId blk = buf.block();
    return SetStringLogRecord::writeToLog(d_lm, d_txnum, blk, offset, oldval);
}

void RecoveryManager::doRollback() {
    simpledb::log::LogIterator it = d_lm->iterator();
    while (it.hasNext()) {
        std::vector<char>  record = it.next();
        auto rec = LogRecordBuilder::build(record);
        if (rec->txnum() == d_txnum) {
            if (rec->op() == LogRecord::START) 
                break;
            rec->undo(*d_tx);
        }
    }
}

void RecoveryManager::doRecover() {
    std::vector<int> finnishedTxs{};
    simpledb::log::LogIterator it = d_lm->iterator();
    while (it.hasNext()) {
        std::vector<char>  bytes = it.next();
        auto rec = LogRecordBuilder::build(bytes);
        if (rec->op() == LogRecord::CHECKPOINT)
            return;
        if (rec->op() == LogRecord::COMMIT || rec->op() == LogRecord::ROLLBACK) {
            finnishedTxs.push_back(rec->txnum());
        } else if (std::find(finnishedTxs.begin(), finnishedTxs.end(), rec->txnum()) == finnishedTxs.end()) {
            rec->undo(*d_tx);
        }
    }
}

} // namespace simpledb::tx::recovery
