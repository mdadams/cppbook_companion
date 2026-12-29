cmake_minimum_required(VERSION 3.10)

project(StackDemo)

set(CMAKE_CXX_STANDARD 17)

option(ENABLE_COVERAGE "Enable code coverage" OFF)

set(INCLUDES "include")

add_executable(${PROJECT_NAME} main.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC ${INCLUDES})

find_package(GTest REQUIRED)
include(GoogleTest)
add_executable(StackTests tests/test.cpp)
target_include_directories(StackTests PUBLIC ${INCLUDES})
target_link_libraries(StackTests PRIVATE GTest::gtest_main)
gtest_discover_tests(StackTests)

if(ENABLE_COVERAGE)
    target_compile_options(StackTests PRIVATE --coverage -O0)
    target_link_options(StackTests PRIVATE --coverage)
endif()

# mkdir build
# cd build
# run from build folder:
# cmake .. -DENABLE_COVERAGE=ON
# run from build folder:
# cmake .. -DENABLE_COVERAGE=ON
# make
# then run the generated executables (important to run StackTests for later coverage report)
# ./StackDemo
# ./StackTests
# then either the following command to have the textual coverage output:
# gcov CMakeFiles/StackTests.dir/tests/test.cpp.gcno
# or directly for nice visualization:
# gcovr --root .. --html-details -o coverage.html