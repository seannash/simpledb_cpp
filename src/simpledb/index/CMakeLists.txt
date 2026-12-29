add_library(simpledb_index
    Index.cpp
    hash/HashIndex.cpp
    btree/BTPage.cpp
    btree/BTreeLeaf.cpp
    btree/BTreeDir.cpp
    btree/DirEntry.cpp
    btree/BTreeIndex.cpp
    query/IndexSelectScan.cpp
    planner/IndexSelectPlan.cpp
    planner/IndexJoinPlan.cpp
    query/IndexJoinScan.cpp
    planner/IndexUpdatePlanner.cpp
)

target_include_directories(simpledb_index
    PUBLIC
        ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(simpledb_index
    PUBLIC
        simpledb_record
        simpledb_query
)

add_executable(index_retrieval_test
    IndexRetrievalTest.cpp
)

target_link_libraries(index_retrieval_test
    PRIVATE
        simpledb_server
)

add_executable(index_update_test
    IndexUpdateTest.cpp
)

target_link_libraries(index_update_test
    PRIVATE
        simpledb_server
)

add_executable(index_select_test
    query/IndexSelectTest.cpp
)

target_link_libraries(index_select_test
    PRIVATE
        simpledb_server
)

add_executable(btree_index_test
    btree/BTreeIndex.t.cpp
)

target_link_libraries(btree_index_test
    PRIVATE
        simpledb_server
        Catch2::Catch2WithMain
)

add_test(NAME btree_index_test COMMAND btree_index_test)

# The three programs below read the "studentdb" database in the current
# directory. Have create_student_db_index create a fresh one, with its indexes,
# before they run.
set(STUDENTDB_DIR ${CMAKE_CURRENT_BINARY_DIR}/studentdb_test)
file(MAKE_DIRECTORY ${STUDENTDB_DIR})

add_test(NAME remove_old_studentdb
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${STUDENTDB_DIR}/studentdb)
add_test(NAME create_studentdb
    COMMAND create_student_db_index
    WORKING_DIRECTORY ${STUDENTDB_DIR})
set_tests_properties(remove_old_studentdb PROPERTIES FIXTURES_SETUP no_studentdb)
set_tests_properties(create_studentdb PROPERTIES
    FIXTURES_REQUIRED no_studentdb
    FIXTURES_SETUP studentdb)

foreach(name index_select_test index_retrieval_test index_update_test)
    add_test(NAME ${name} COMMAND ${name} WORKING_DIRECTORY ${STUDENTDB_DIR})
    # Locks are held in memory, so only one process may use the database.
    set_tests_properties(${name} PROPERTIES
        FIXTURES_REQUIRED studentdb
        RESOURCE_LOCK studentdb)
endforeach()

# Student 6 has one grade, found once by hand and once by an index scan.
set_tests_properties(index_select_test PROPERTIES
    PASS_REGULAR_EXPRESSION "Index: studentid\nA\nA\n")
# The math majors.
set_tests_properties(index_retrieval_test PROPERTIES
    PASS_REGULAR_EXPRESSION "pat\nkim\nsue\namy\n")
# Joe is gone and Sam is new.
set_tests_properties(index_update_test PROPERTIES
    PASS_REGULAR_EXPRESSION "\namy 2\nmax 3\nsue 4\nbob 5\nkim 6\nart 7\npat 8\nlee 9\nsam 11\n")
