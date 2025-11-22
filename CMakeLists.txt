cmake_minimum_required(VERSION 3.10)
project(BidirectionalListProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(GTest REQUIRED)

add_executable(bidirectional_list_main
    main.cpp
    src/fixed_block_memory_resource.cpp
)

add_executable(bidirectional_list_tests
    tests/tests.cpp
    src/fixed_block_memory_resource.cpp
)

target_link_libraries(bidirectional_list_tests GTest::gtest GTest::gtest_main)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(bidirectional_list_tests PRIVATE -pthread)
    target_link_libraries(bidirectional_list_tests pthread)
endif()

target_include_directories(bidirectional_list_main PRIVATE includes)
target_include_directories(bidirectional_list_tests PRIVATE includes)