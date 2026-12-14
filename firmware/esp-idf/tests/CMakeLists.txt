cmake_minimum_required(VERSION 3.16)
project(aircube_tests LANGUAGES C)

enable_testing()
add_executable(test_measurements test_measurements.c ../main/measurements.c)
target_include_directories(test_measurements PRIVATE ../main)
add_test(NAME measurements COMMAND test_measurements)
