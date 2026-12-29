add_library(simpledb_materialize
    TempTable.cpp
    MaterializePlan.cpp
    RecordComparator.cpp
    SortPlan.cpp
    SortScan.cpp
    MaxFn.cpp
    CountFn.cpp
    AggregateFn.cpp
    GroupByPlan.cpp
    GroupByScan.cpp
    GroupValue.cpp
    MergeJoinScan.cpp
    MergeJoinPlan.cpp
)

target_include_directories(simpledb_materialize
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(simpledb_materialize
    PUBLIC
        simpledb_record
        simpledb_tx
        simpledb_plan
        simpledb_query
)


add_executable(sort_test
    Sort.t.cpp
)

target_link_libraries(sort_test
    PRIVATE
        simpledb_server
        simpledb_materialize
        Catch2::Catch2WithMain
)

add_test(NAME sort_test COMMAND sort_test)
