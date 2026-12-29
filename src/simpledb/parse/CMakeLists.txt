add_library(simpledb_parser
    Lexer.cpp
    Parser.cpp
    InsertData.cpp
    ModifyData.cpp
    CreateTableData.cpp
    DeleteData.cpp
    CreateIndexData.cpp
    QueryData.cpp
    CreateViewData.cpp
)
target_include_directories(simpledb_parser
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/simpledb/parser
)
target_link_libraries(simpledb_parser
    PUBLIC
)

add_executable(parser_unit_tests
    Lexer.t.cpp
)
target_include_directories(parser_unit_tests
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/simpledb/parser
)
target_link_libraries(parser_unit_tests
    PUBLIC
        simpledb_parser
        Catch2::Catch2WithMain
)


add_test(NAME parser_unit_tests COMMAND parser_unit_tests)
