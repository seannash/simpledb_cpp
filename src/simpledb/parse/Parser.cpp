#include "simpledb/parse/Parser.hpp"
#include <stdexcept>

#include <iostream>

namespace simpledb::parse {

Parser::Parser(std::string_view line)
    : d_lex(line) {
}

std::string Parser::parseField() {
    return d_lex.eatId();
}

std::shared_ptr<simpledb::query::Constant> Parser::parseConstant() {
    if (d_lex.matchIntConstant()) {
        return std::make_shared<simpledb::query::Constant>(d_lex.eatIntConstant());
    }
    return std::make_shared<simpledb::query::Constant>(d_lex.eatStringConstant());
}

std::shared_ptr<simpledb::query::Expression> Parser::parseExpression() {
    if (d_lex.matchId()) {
        return std::make_shared<simpledb::query::Expression>(d_lex.eatId());
    }
    return std::make_shared<simpledb::query::Expression>(*parseConstant());
}

std::shared_ptr<simpledb::query::Term> Parser::parseTerm() {
    auto lhs = parseExpression();
    d_lex.eatDelim('=');
    auto rhs = parseExpression();
    return std::make_shared<simpledb::query::Term>(lhs, rhs);
}

std::shared_ptr<simpledb::query::Predicate> Parser::parsePredicate() {
    auto pred = std::make_shared<simpledb::query::Predicate>(parseTerm());
    if (d_lex.matchKeyword("and")) {
        d_lex.eatKeyword("and");
        pred->conjoinWith(parsePredicate());
    }
    return pred;
}

QueryData Parser::query() {
    d_lex.eatKeyword("select");
    auto selectList = parseSelectList();
    d_lex.eatKeyword("from");
    auto tableList = parseTableList();
    auto pred = std::make_shared<simpledb::query::Predicate>();
    if (d_lex.matchKeyword("where")) {
        d_lex.eatKeyword("where");
        pred = parsePredicate();
    }
    return QueryData(selectList, tableList, pred);
}

Parser::queryT Parser::parseUpdateCommand() {
    if (d_lex.matchKeyword("insert")) {
        return parseInsert();
    } else if (d_lex.matchKeyword("delete")) {
        return parseDelete();
    } else if (d_lex.matchKeyword("update")) {
        return parseModify();
    }
    return parseCreate();
}

Parser::queryT Parser::parseCreate() {
    d_lex.eatKeyword("create");
    if (d_lex.matchKeyword("table")) {
        return parseCreateTable();
    } else if (d_lex.matchKeyword("view")) {
        return parseCreateView();
    } else if (d_lex.matchKeyword("index")) {
        return parseCreateIndex();
    }
    throw BadSyntaxException();
}

DeleteData Parser::parseDelete() {
    d_lex.eatKeyword("delete");
    d_lex.eatKeyword("from");
    auto tableName = d_lex.eatId();
    auto pred = std::make_shared<simpledb::query::Predicate>();
    if (d_lex.matchKeyword("where")) {
        d_lex.eatKeyword("where");
        pred = parsePredicate();
    }
    return DeleteData(tableName, pred);
}

InsertData Parser::parseInsert() {
    d_lex.eatKeyword("insert");
    d_lex.eatKeyword("into");
    auto tableName = d_lex.eatId();
    d_lex.eatDelim('(');
    auto fields = parseFieldList();
    d_lex.eatDelim(')');
    d_lex.eatKeyword("values");
    d_lex.eatDelim('(');
    auto values = parseConstList();
    d_lex.eatDelim(')');
    if (fields.size() != values.size()) {
        throw BadSyntaxException();
    }
    return InsertData(tableName, fields, values);
}

ModifyData Parser::parseModify() {
    d_lex.eatKeyword("update");
    auto tableName = d_lex.eatId();
    d_lex.eatKeyword("set");
    auto targetField = parseField();
    d_lex.eatDelim('=');
    auto newValue = parseExpression();
    auto predicate = std::make_shared<simpledb::query::Predicate>();
    if (d_lex.matchKeyword("where")) {
        d_lex.eatKeyword("where");
        predicate = parsePredicate();
    }
    return ModifyData(tableName, targetField, newValue, predicate);
}

CreateViewData Parser::parseCreateView() {
    d_lex.eatKeyword("view");
    auto viewName = d_lex.eatId();
    d_lex.eatKeyword("as");
    QueryData queryData = query();
    return CreateViewData(viewName, queryData);
}

CreateIndexData Parser::parseCreateIndex() {
    d_lex.eatKeyword("index");
    auto indexName = d_lex.eatId();
    d_lex.eatKeyword("on");
    auto tableName = d_lex.eatId();
    d_lex.eatDelim('(');
    auto fieldName = parseField();
    d_lex.eatDelim(')');
    return CreateIndexData(indexName, tableName, fieldName);
}

CreateTableData Parser::parseCreateTable() {
    d_lex.eatKeyword("table");
    auto tableName = d_lex.eatId();
    d_lex.eatDelim('(');
    auto fields = parseFieldDefs();
    d_lex.eatDelim(')');
    return CreateTableData(tableName, fields);
}

std::vector<std::string> Parser::parseSelectList() {
    std::vector<std::string> fields;
    fields.push_back(parseField());
    while (d_lex.matchDelim(',')) {
        d_lex.eatDelim(',');
        fields.push_back(parseField());
    }
    return fields;
}

std::vector<std::string> Parser::parseTableList() {
    std::vector<std::string> tables;
    tables.push_back(parseField());
    while (d_lex.matchDelim(',')) {
        d_lex.eatDelim(',');
        tables.push_back(parseField());
    }
    return tables;
}

std::vector<std::string> Parser::parseFieldList() {
    std::vector<std::string> fields;
    fields.push_back(parseField());
    while (d_lex.matchDelim(',')) {
        d_lex.eatDelim(',');
        fields.push_back(parseField());
    }
    return fields;
}

std::vector<simpledb::query::Constant> Parser::parseConstList() {
    std::vector<simpledb::query::Constant> constants;
    constants.push_back(*parseConstant());
    while (d_lex.matchDelim(',')) {
        d_lex.eatDelim(',');
        constants.push_back(*parseConstant());
    }
    return constants;
}

simpledb::record::Schema Parser::parseFieldDefs() {
    simpledb::record::Schema schema;
    schema.addAll(parseFieldDef());
    while (d_lex.matchDelim(',')) {
        d_lex.eatDelim(',');
        schema.addAll(parseFieldDefs());
    }
    return schema;
}

simpledb::record::Schema Parser::parseFieldDef() {
    auto fieldName = parseField();
    return fieldType(fieldName);
}

simpledb::record::Schema Parser::fieldType(std::string_view fieldName) {
    simpledb::record::Schema schema{};
    if (d_lex.matchKeyword("int")) {
        d_lex.eatKeyword("int");
        schema.addIntField(fieldName);
    } else {
        d_lex.eatKeyword("varchar");
        d_lex.eatDelim('(');
        int length = d_lex.eatIntConstant();
        d_lex.eatDelim(')');
        schema.addStringField(fieldName, length);
    }
    return schema;
}

} // namespace simpledb::parse
