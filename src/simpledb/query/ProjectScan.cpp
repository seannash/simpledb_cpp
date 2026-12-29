#include "simpledb/query/ProjectScan.hpp"
#include <algorithm>
#include <stdexcept>

namespace simpledb::query {

ProjectScan::ProjectScan(std::shared_ptr<Scan> scan, std::span<std::string> fields)
: d_scan(scan)
, d_fields(fields.begin(), fields.end())
{}

void ProjectScan::beforeFirst() {
    d_scan->beforeFirst();
}

bool ProjectScan::next() {
    return d_scan->next();
}

int ProjectScan::getInt(std::string_view field) {
    if (!hasField(field)) {
        throw std::runtime_error("Field not in projection: " + std::string(field));
    }
    return d_scan->getInt(field);
}

std::string ProjectScan::getString(std::string_view field) {
    if (!hasField(field)) {
        throw std::runtime_error("Field not in projection: " + std::string(field));
    }
    return d_scan->getString(field);
}

simpledb::query::Constant ProjectScan::getVal(std::string_view field) {
    if (!hasField(field)) {
        throw std::runtime_error("Field not in projection: " + std::string(field));
    }
    return d_scan->getVal(field);
}

bool ProjectScan::hasField(std::string_view field) {
    std::string lowerField = std::string(field);
    std::transform(lowerField.begin(), lowerField.end(), lowerField.begin(), ::tolower);
    return std::find(d_fields.begin(), d_fields.end(), lowerField) != d_fields.end();
}

void ProjectScan::close() {
    d_scan->close();
}

} // namespace simpledb::query
