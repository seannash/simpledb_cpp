#include "simpledb/query/ProductScan.hpp"
#include <stdexcept>

namespace simpledb::query {

ProductScan::ProductScan(std::unique_ptr<Scan> leftScan, std::unique_ptr<Scan> rightScan)
    : d_leftScan(std::move(leftScan))
    , d_rightScan(std::move(rightScan))
{
    beforeFirst();
}

void ProductScan::beforeFirst() {
    d_leftScan->beforeFirst();
    d_leftScan->next();
    d_rightScan->beforeFirst();
}

bool ProductScan::next() {
    if (d_rightScan->next()) {
        return true;
    } else {
        d_rightScan->beforeFirst();
        return d_rightScan->next() && d_leftScan->next();
    }
}

int ProductScan::getInt(std::string_view field) {
    if (d_leftScan->hasField(field)) {
        return d_leftScan->getInt(field);
    }
    return d_rightScan->getInt(field);
}

std::string ProductScan::getString(std::string_view field) {
    if (d_leftScan->hasField(field)) {
        return d_leftScan->getString(field);
    }
    return d_rightScan->getString(field);
}

simpledb::query::Constant ProductScan::getVal(std::string_view field) {
    if (d_leftScan->hasField(field)) {
        return d_leftScan->getVal(field);
    }
    return d_rightScan->getVal(field);
}

bool ProductScan::hasField(std::string_view field) {
    return d_leftScan->hasField(field) || d_rightScan->hasField(field);
}

void ProductScan::close() {
    d_leftScan->close();
    d_rightScan->close();
}

void ProductScan::releaseRight() {
    d_rightScan.reset();
}

void ProductScan::setRight(std::unique_ptr<Scan> rightScan) {
    d_rightScan = std::move(rightScan);
    beforeFirst();
}

} // namespace simpledb::query
