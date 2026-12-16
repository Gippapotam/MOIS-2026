cmake_minimum_required(VERSION 3.10)
project(MOIS_Lab2_Variant5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(mois_lab2 main.cpp)

# Файлы читаются и записываются в папке с main.cpp.
# CMake обновляет путь при открытии проекта в новой папке.
target_compile_definitions(mois_lab2 PRIVATE
    PROJECT_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
