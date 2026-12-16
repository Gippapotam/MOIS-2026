cmake_minimum_required(VERSION 3.16)
project(MOIS_Lab4_CLion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab4_tests main.cpp)
# Абсолютный путь позволяет запускать из любой рабочей папки.
target_compile_definitions(lab4_tests PRIVATE LAB4_TEST_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests")

enable_testing()
add_test(NAME lab4_all_tests COMMAND lab4_tests)
