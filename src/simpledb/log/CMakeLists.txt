add_library(simpledb_log
    LogIterator.cpp
    LogManager.cpp
)

target_include_directories(simpledb_log
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(simpledb_log
    PUBLIC
        simpledb_file
)

add_executable(log_test LogTest.cpp)
target_include_directories(log_test
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(log_test
    PUBLIC
        simpledb_log
        simpledb_file
)
add_executable(log_manager_test LogManager.t.cpp)
target_link_libraries(log_manager_test
    PRIVATE
        simpledb_log
        simpledb_file
        Catch2::Catch2WithMain
)
add_test(NAME log_manager_test COMMAND log_manager_test)
