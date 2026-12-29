#pragma once

#include "simpledb/query/Scan.hpp"
#include "simpledb/query/ProductScan.hpp"
#include "simpledb/record/Layout.hpp"
#include "simpledb/tx/Transaction.hpp"

#include <memory>
#include <string>

namespace simpledb::multibuffer {

class MultibufferProductScan : public simpledb::query::Scan {
public:

    MultibufferProductScan(std::shared_ptr<simpledb::tx::Transaction> tx,
                          std::shared_ptr<simpledb::query::Scan> lhsscan,
                          std::string tblname,
                          simpledb::record::Layout layout);

    void close() override;
    void beforeFirst() override;
    bool next() override;
    int getInt(std::string_view field) override;
    std::string getString(std::string_view field) override;
    simpledb::query::Constant getVal(std::string_view field) override;
    bool hasField(std::string_view field) override;

private:
    bool useNextChunk();

    std::shared_ptr<simpledb::tx::Transaction> d_tx;
    std::shared_ptr<simpledb::query::Scan> d_lhsscan;
    std::shared_ptr<simpledb::query::Scan> d_rhsscan;
    std::shared_ptr<simpledb::query::Scan> d_prodscan;
    std::string d_filename;
    simpledb::record::Layout d_layout;
    int d_chunksize;
    int d_nextblknum;
    int d_filesize;
};

} // namespace simpledb::multibuffer 