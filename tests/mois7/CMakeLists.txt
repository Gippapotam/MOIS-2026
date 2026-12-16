cmake_minimum_required(VERSION 3.16)
project(MOIS_Lab7_V6 LANGUAGES CXX)

add_executable(mois_lab7 main.cpp)
target_compile_features(mois_lab7 PRIVATE cxx_std_17)
target_compile_definitions(mois_lab7 PRIVATE LAB_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
if(MSVC)
    target_compile_options(mois_lab7 PRIVATE /utf-8)
endif()
