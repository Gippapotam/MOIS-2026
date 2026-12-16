cmake_minimum_required(VERSION 3.16)
project(MOIS_Lab1_CLion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(lab1 main.cpp)
add_executable(graph_generator generator.cpp)

# Каждый тест запускает один и тот же код в своей рабочей папке.
enable_testing()
function(add_lab_case case_name expected_exit expected_components)
    add_test(
        NAME ${case_name}
        COMMAND "${CMAKE_COMMAND}"
            "-DPROGRAM=$<TARGET_FILE:lab1>"
            "-DCASE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/${case_name}"
            "-DEXPECTED_EXIT=${expected_exit}"
            "-DEXPECTED_COMPONENTS=${expected_components}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/RunCase.cmake"
    )
endfunction()

add_lab_case(test01_main30 0 4)
add_lab_case(test02_graph50 0 12)
add_lab_case(test03_invalid_vertex 1 0)
add_lab_case(test04_complete4 0 1)
add_lab_case(test05_isolated5 0 5)
add_lab_case(test06_chain5 0 1)
add_lab_case(test07_single_vertex 0 1)

# Для запуска всех проверок собрать цель run_all_tests.
add_custom_target(run_all_tests
    COMMAND "${CMAKE_CTEST_COMMAND}" --output-on-failure
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
    DEPENDS lab1
    USES_TERMINAL
)
