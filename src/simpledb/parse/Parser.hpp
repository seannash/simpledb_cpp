
#pragma once

#include <string_view>
#include <vector>
#include <variant>

#include "simpledb/parse/Lexer.hpp"
#include "simpledb/query/Constant.hpp"
#include "simpledb/query/Expression.hpp"
#include "simpledb/query/Term.hpp"
#include "simpledb/query/Predicate.hpp"
#include "simpledb/record/Schema.hpp"
#include "simpledb/parse/InsertData.hpp"
#include "simpledb/parse/ModifyData.hpp"
#include "simpledb/parse/CreateTableData.hpp"
#include "simpledb/parse/DeleteData.hpp"
#include "simpledb/parse/CreateIndexData.hpp"
#include "simpledb/parse/QueryData.hpp"
#include "simpledb/parse/CreateViewData.hpp"

namespace simpledb::parse {

class Parser {
public:
    using queryT = std::variant<InsertData, ModifyData, DeleteData, CreateTableData, CreateViewData, CreateIndexData>;

    Parser(std::string_view line);

    std::string parseField();
    std::shared_ptr<simpledb::query::Constant> parseConstant();
    std::shared_ptr<simpledb::query::Expression> parseExpression();
    std::shared_ptr<simpledb::query::Term> parseTerm();
    std::shared_ptr<simpledb::query::Predicate> parsePredicate();

    QueryData query();
    queryT parseUpdateCommand();
    queryT parseCreate();
    DeleteData parseDelete();
    InsertData parseInsert();
    ModifyData parseModify();
    CreateTableData parseCreateTable();
    CreateViewData parseCreateView();
    CreateIndexData parseCreateIndex();

private:

    Lexer d_lex;

    std::vector<std::string> parseSelectList();
    std::vector<std::string> parseTableList();
    std::vector<std::string> parseFieldList();
    std::vector<simpledb::query::Constant> parseConstList();
    simpledb::record::Schema parseFieldDefs();
    simpledb::record::Schema parseFieldDef();
    simpledb::record::Schema fieldType(std::string_view fieldName);

};

} // namespace simpledb::parse