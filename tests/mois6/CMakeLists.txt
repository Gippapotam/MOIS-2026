cmake_minimum_required(VERSION 3.16)
project(MOIS_Lab6_V5 LANGUAGES CXX)

add_executable(lab6 main.cpp)
target_compile_features(lab6 PRIVATE cxx_std_11)
target_compile_definitions(lab6 PRIVATE PROJECT_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

enable_testing()
foreach(id IN ITEMS 01 02 03 04 05 06 07 08 09 10)
    add_test(NAME test_${id}
        COMMAND "${CMAKE_COMMAND}"
            "-DPROGRAM=$<TARGET_FILE:lab6>"
            "-DCASE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/${id}"
            "-DRESULT=${CMAKE_CURRENT_BINARY_DIR}/test_${id}_output.txt"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check.cmake")
endforeach()
