add_library(simpledb_jdbc STATIC
    DriverAdapter.cpp
    ConnectionAdapter.cpp
    StatementAdapter.cpp
    ResultSetAdapter.cpp
    embedded/EmbeddedDriver.cpp
    embedded/EmbeddedConnection.cpp
    embedded/EmbeddedStatement.cpp
    embedded/EmbeddedResultSet.cpp
    embedded/EmbeddedMetadata.cpp
    MetadataAdapter.cpp
)
target_include_directories(simpledb_jdbc
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(simpledb_jdbc
    PUBLIC
        jdbc
        simpledb_server
)

add_executable(embedded_test embedded/EmbededTest.cpp)
target_include_directories(embedded_test
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(embedded_test
    PUBLIC
        simpledb_jdbc
)

add_executable(embedded_jdbc_test embedded/Embedded.t.cpp)
target_link_libraries(embedded_jdbc_test
    PRIVATE
        simpledb
        Catch2::Catch2WithMain
)
add_test(NAME embedded_jdbc_test COMMAND embedded_jdbc_test)
