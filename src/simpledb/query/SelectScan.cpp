#include "simpledb/query/SelectScan.hpp"
#include <stdexcept>

namespace simpledb::query {

SelectScan::SelectScan(std::shared_ptr<Scan> scan, std::shared_ptr<Predicate> pred)
: d_scan(scan)
, d_predicate(pred) {
}

void SelectScan::beforeFirst() {
    d_scan->beforeFirst();
}

bool SelectScan::next() {
    while (d_scan->next()) {
        if (d_predicate->isSatisfied(*d_scan)) {
            return true;
        }
    }
    return false;
}

int SelectScan::getInt(std::string_view field) {
    return d_scan->getInt(field);
}

std::string SelectScan::getString(std::string_view field) {
    return d_scan->getString(field);
}

simpledb::query::Constant SelectScan::getVal(std::string_view field) {
    return d_scan->getVal(field);
}

bool SelectScan::hasField(std::string_view field) {
    return d_scan->hasField(field);
}

void SelectScan::close() {
    d_scan->close();
}

void SelectScan::setInt(std::string_view field, int val) {
    auto us = std::dynamic_pointer_cast<UpdateScan>(d_scan);
    if (us) {
        us->setInt(field, val);
    } else {
        throw std::runtime_error("Underlying scan is not an UpdateScan");
    }
}

void SelectScan::setString(std::string_view field, std::string_view val) {
    auto us = std::dynamic_pointer_cast<UpdateScan>(d_scan);
    if (us) {
        us->setString(field, val);
    } else {
        throw std::runtime_error("Underlying scan is not an UpdateScan");
    }
}

void SelectScan::setVal(std::string_view field, simpledb::query::Constant val) {
    auto us = std::dynamic_pointer_cast<UpdateScan>(d_scan);
    if (us) {
        us->setVal(field, val);
    } else {
        throw std::runtime_error("Underlying scan is not an UpdateScan");
    }
}

void SelectScan::insert() {
    auto us = std::dynamic_pointer_cast<UpdateScan>(d_scan);
    if (us) {
        us->insert();
    } else {
        throw std::runtime_error("Underlying scan is not an UpdateScan");
    }
}

void SelectScan::deleteRecord() {
    auto us = std::dynamic_pointer_cast<UpdateScan>(d_scan);
    if (us) {
        us->deleteRecord();
    } else {
        throw std::runtime_error("Underlying scan is not an UpdateScan");
    }
}

simpledb::record::RID SelectScan::currentRid() {
    auto us = std::dynamic_pointer_cast<UpdateScan>(d_scan);
    if (us) {
        return us->currentRid();
    } else {
        throw std::runtime_error("Underlying scan is not an UpdateScan");
    }
}

void SelectScan::moveToRid(simpledb::record::RID rid) {
    auto us = std::dynamic_pointer_cast<UpdateScan>(d_scan);
    if (us) {
        us->moveToRid(rid);
    } else {
        throw std::runtime_error("Underlying scan is not an UpdateScan");
    }
}

} // namespace simpledb::query
