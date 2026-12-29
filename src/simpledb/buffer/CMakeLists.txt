add_library(simpledb_buffer
    Buffer.cpp
    BufferManager.cpp
)

target_include_directories(simpledb_buffer
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(simpledb_buffer
    PUBLIC
        simpledb_file
        simpledb_log
)

# Add test executable
add_executable(buffer_test
    BufferTest.cpp
)
target_include_directories(buffer_test
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(buffer_test
    PRIVATE
        simpledb_buffer
)
add_executable(buffer_manager_test
    BufferManager.t.cpp
)
target_link_libraries(buffer_manager_test
    PRIVATE
        simpledb_buffer
        Catch2::Catch2WithMain
)
add_test(NAME buffer_manager_test COMMAND buffer_manager_test)
