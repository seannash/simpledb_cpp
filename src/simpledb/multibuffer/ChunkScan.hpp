#pragma once

#include "simpledb/query/Scan.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/record/RecordPage.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <memory>
#include <string>
#include <vector>

namespace simpledb::multibuffer {

class ChunkScan : public simpledb::query::Scan {
public:

    ChunkScan(simpledb::tx::Transaction& tx,
              std::string filename,
              std::shared_ptr<const simpledb::record::Layout> layout,
              int startbnum,
              int endbnum);

    void close() override;
    void beforeFirst() override;
    bool next() override;
    int getInt(std::string_view field) override;
    std::string getString(std::string_view field) override;
    simpledb::query::Constant getVal(std::string_view field) override;
    bool hasField(std::string_view field) override;

private:
    void moveToBlock(int blknum);
    simpledb::record::RecordPage& page();

    std::vector<simpledb::record::RecordPage> d_buffs;  // one page per block of the chunk
    std::string d_filename;
    std::shared_ptr<const simpledb::record::Layout> d_layout;
    int d_startbnum;
    int d_endbnum;
    int d_currentbnum;
    int d_currentslot;
};

} // namespace simpledb::multibuffer