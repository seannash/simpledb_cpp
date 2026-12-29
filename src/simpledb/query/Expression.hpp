#pragma once

#include "simpledb/query/Constant.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/query/Scan.hpp"

#include <string>
#include <memory>

namespace simpledb::query {

class Expression {
public:

    Expression(Constant val);
    Expression(std::string fieldName);
    ~Expression() = default;
    
    bool isFieldName() const;
    bool isConstant() const;
    
    std::string asFieldName() const;
    Constant asConstant() const;
    
    Constant evaluate(simpledb::query::Scan& scan) const;
    bool appliesTo(const simpledb::record::Schema& schema) const;
    std::string toString() const;

private:
    bool d_isFieldName;
    Constant d_val;
    std::string d_fieldName;
};

std::ostream& operator<<(std::ostream& os, const Expression& e);

} // namespace simpledb::query
