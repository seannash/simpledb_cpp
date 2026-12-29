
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
    using query_t = std::variant<InsertData, ModifyData, DeleteData, CreateTableData, CreateViewData, CreateIndexData>;

    Parser(std::string_view line);

    std::string parse_field();
    std::shared_ptr<simpledb::query::Constant> parse_constant();
    std::shared_ptr<simpledb::query::Expression> parse_expression();
    std::shared_ptr<simpledb::query::Term> parse_term();
    std::shared_ptr<simpledb::query::Predicate> parse_predicate();

    QueryData query();
    query_t parse_update_command();
    query_t parse_create();
    DeleteData parse_delete();
    InsertData parse_insert();
    ModifyData parse_modify();
    CreateTableData parse_create_table();
    CreateViewData parse_create_view();
    CreateIndexData parse_create_index();

private:

    Lexer d_lex;

    std::vector<std::string> parse_select_list();
    std::vector<std::string> parse_table_list();
    std::vector<std::string> parse_field_list();
    std::vector<simpledb::query::Constant> parse_const_list();
    simpledb::record::Schema parse_field_defs();
    simpledb::record::Schema parse_field_def();
    simpledb::record::Schema field_type(std::string_view field_name);

};

} // namespace simpledb::parse