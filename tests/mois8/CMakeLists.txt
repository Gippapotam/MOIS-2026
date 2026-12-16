cmake_minimum_required(VERSION 3.16)
project(MOIS_Lab8_V5 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(MOIS_Lab8_V5 main.cpp)
configure_file(input.txt input.txt COPYONLY)

enable_testing()
foreach(id IN ITEMS 01 02 03 04 05 06 07 08 09 10)
    add_test(NAME test_${id}
        COMMAND "${CMAKE_COMMAND}"
            "-DPROGRAM=$<TARGET_FILE:MOIS_Lab8_V5>"
            "-DCASE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/${id}"
            "-DRUN_DIR=${CMAKE_CURRENT_BINARY_DIR}/test_${id}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check.cmake")
endforeach()
