
add_library(simpledb_query STATIC
    Scan.cpp
    UpdateScan.cpp
    SelectScan.cpp
    ProjectScan.cpp
    ProductScan.cpp
    Term.cpp
    Constant.cpp
    Expression.cpp
    Predicate.cpp
)

target_include_directories(simpledb_query
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(simpledb_query
    PUBLIC
)

add_executable(query_unit_tests
    Constant.t.cpp
    Predicate.t.cpp
)
target_include_directories(query_unit_tests
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/simpledb/query
)
target_link_libraries(query_unit_tests
    PUBLIC
        simpledb
        Catch2::Catch2WithMain
)

add_test(NAME query_unit_tests COMMAND query_unit_tests)
