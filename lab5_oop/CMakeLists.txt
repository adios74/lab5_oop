add_executable(lab5_oop lab5_main.cpp src/lab5_func.cpp)
add_executable(lab5_tests test/lab5_tests.cpp src/lab5_func.cpp)
target_link_libraries(lab5_tests GTest::gtest_main)