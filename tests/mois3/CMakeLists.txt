cmake_minimum_required(VERSION 3.16)
project(MOIS_Lab3_CLion LANGUAGES CXX)

add_executable(MOIS_Lab3 main.cpp)
set_target_properties(MOIS_Lab3 PROPERTIES
    CXX_STANDARD 11
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

# Пути к файлам тестов не зависят от рабочей папки запуска.
target_compile_definitions(MOIS_Lab3 PRIVATE
    LAB_TESTS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests"
)
