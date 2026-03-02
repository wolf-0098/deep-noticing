cmake_minimum_required(VERSION 3.10)
project(deep-noticing VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Définition de la librairie

add_library(deep_noticing INTERFACE)

target_include_directories(deep_noticing INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# 2. Tests : compilation du main

add_executable(sandbox tests/main.cpp)
target_link_libraries(sandbox PRIVATE deep_noticing)

# 3. Ajout du dossier examples
target_include_directories(sandbox PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/examples)