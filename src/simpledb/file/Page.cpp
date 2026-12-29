#include "Page.hpp"
#include <cstring>
#include <stdexcept>
#include <iostream>
namespace simpledb::file {

Page::Page(int pageSize)
: d_data(pageSize), d_bufferWrapper(d_data) {}

int Page::getInt(int offset) const {
    return d_bufferWrapper.getInt(offset);
}

void Page::setInt(int offset, int value) {
    d_bufferWrapper.setInt(offset, value);
}   

std::vector<char> Page::getBytes(int offset) const {
    return d_bufferWrapper.getBytes(offset);
}   

void Page::setBytes(int offset, const std::span<char>& value) {
    d_bufferWrapper.setBytes(offset, value);
}   

std::string Page::getString(int offset) const {
    return d_bufferWrapper.getString(offset);
}   

void Page::setString(int offset, std::string_view value) {
    d_bufferWrapper.setString(offset, value);
}      

std::vector<char>* Page::contents() {
    return &d_data;
}   

} // namespace simpledb::file