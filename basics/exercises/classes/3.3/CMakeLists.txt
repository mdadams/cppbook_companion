cmake_minimum_required(VERSION 3.10)
project(HistogramDemo)

set(CMAKE_CXX_STANDARD 17)

option(ENABLE_COVERAGE "Enable code coverage" OFF)

#lets make flag global:
if(ENABLE_COVERAGE)
    add_compile_options(--coverage -O0)
    add_link_options(--coverage)
endif()

set(INCLUDES "include")

add_executable(${PROJECT_NAME} main.cpp)
target_include_directories(${PROJECT_NAME} PUBLIC ${INCLUDES})

# adding tests
find_package(GTest REQUIRED)
include(GoogleTest)
add_executable(HistogramTests tests/test.cpp tests/test-fixture.cpp)
target_include_directories(HistogramTests PUBLIC ${INCLUDES})
target_link_libraries(HistogramTests PRIVATE GTest::gtest_main)
gtest_discover_tests(HistogramTests)

# mkdir build
# cd build
# run from build folder:
# cmake .. -DENABLE_COVERAGE=ON
# make
# then run the subject executables (important for coverage test cause here they both are compiled with --coverage)
# ./HistogramDemo (or watch -n 1 ./HistogramDemo)
# ./HistogramTests
# then either the following two commands to have the textual coverage output:
# gcov CMakeFiles/HistogramTests.dir/tests/test.cpp.gcno
# gcov CMakeFiles/HistogramDemo.dir/main.cpp.gcno
# or directly for nice visualization with html:
# gcovr --root .. --html-details -o coverage.html