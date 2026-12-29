add_library(simpledb_plan
    Plan.cpp
    TablePlan.cpp
    SelectPlan.cpp
    ProjectPlan.cpp
    ProductPlan.cpp
    BasicQueryPlanner.cpp
    BetterQueryPlanner.cpp
    QueryPlanner.cpp
    UpdatePlanner.cpp
    BasicUpdatePlanner.cpp
    Planner.cpp
)

target_include_directories(simpledb_plan
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(simpledb_plan
    PUBLIC
        simpledb_query
        simpledb_record
        simpledb_metadata
        simpledb_tx
        simpledb_parser
)

add_executable(planner_test
    PlannerTest.cpp
)
target_include_directories(planner_test
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(planner_test
    PUBLIC
        simpledb_server
)

add_executable(sql_test
    Sql.t.cpp
)
target_link_libraries(sql_test
    PRIVATE
        simpledb_server
        Catch2::Catch2WithMain
)
add_test(NAME sql_test COMMAND sql_test)

add_executable(select_plan_test
    SelectPlan.t.cpp
)
target_link_libraries(select_plan_test
    PRIVATE
        simpledb
        Catch2::Catch2WithMain
)
add_test(NAME select_plan_test COMMAND select_plan_test)
