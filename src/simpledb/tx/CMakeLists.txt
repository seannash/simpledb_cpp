add_library(simpledb_tx
    Transaction.cpp
    BufferList.cpp
    recovery/RecoveryManager.cpp
    recovery/LogRecord.cpp
    recovery/StartLogRecord.cpp
    recovery/CheckpointLogRecord.cpp
    recovery/CommitLogRecord.cpp
    recovery/RollbackLogRecord.cpp
    recovery/SetIntLogRecord.cpp
    recovery/SetStringLogRecord.cpp
    recovery/LogRecordBuilder.cpp
    concurrency/LockTable.cpp
    concurrency/ConcurrencyManager.cpp
)

target_include_directories(simpledb_tx
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(simpledb_tx
    PUBLIC
        simpledb_file
        simpledb_log
        simpledb_buffer
)

add_executable(tx_test
    TxTest.cpp
)
target_include_directories(tx_test
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(tx_test
    PRIVATE
        simpledb_server
)


add_executable(tx_test_small
    TxTestSmall.cpp
)
target_include_directories(tx_test_small
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(tx_test_small
    PRIVATE
        simpledb_server
)

add_executable(transaction_test
    Transaction.t.cpp
)

target_link_libraries(transaction_test
    PRIVATE
        simpledb_server
        Catch2::Catch2WithMain
)

add_test(NAME transaction_test COMMAND transaction_test)

add_executable(pinned_page_test
    PinnedPage.t.cpp
)
target_link_libraries(pinned_page_test
    PRIVATE
        simpledb
        Catch2::Catch2WithMain
)
add_test(NAME pinned_page_test COMMAND pinned_page_test)
