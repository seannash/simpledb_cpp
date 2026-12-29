# Create JDBC library
add_library(jdbc
    Connection.cpp
    Driver.cpp
    DriverManager.cpp
    FakeInternalConnection.cpp
    InMemoryResultSet.cpp
    Jdbc.cpp
    MockDriver.cpp
    PreparedStatement.cpp
    Properties.cpp
    ResultSet.cpp
    ResultSetMetaData.cpp
    SQLException.cpp
    Statement.cpp

)

# Set include directories
target_include_directories(jdbc
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/..
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

# Set properties
set_target_properties(jdbc PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    POSITION_INDEPENDENT_CODE ON
    OUTPUT_NAME "jdbc"
)

add_executable(jdbc_properties_test Properties.t.cpp)
target_link_libraries(jdbc_properties_test PRIVATE jdbc Catch2::Catch2WithMain)

add_executable(jdbc_test Jdbc.t.cpp)
target_link_libraries(jdbc_test PRIVATE jdbc Catch2::Catch2WithMain)

add_executable(jdbc_fake_data_source_test FakeDataSource.t.cpp FakeDataSource.cpp)
target_link_libraries(jdbc_fake_data_source_test PRIVATE jdbc Catch2::Catch2WithMain)


# Register test with CTest
include(CTest)
add_test(NAME jdbc_properties_test COMMAND jdbc_properties_test)
add_test(NAME jdbc_test COMMAND jdbc_test)
add_test(NAME jdbc_fake_data_source_test COMMAND jdbc_fake_data_source_test)