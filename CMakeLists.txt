cmake_minimum_required(VERSION 3.16)

project(DergOS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)

pkg_check_modules(
    GTK4 REQUIRED IMPORTED_TARGET gtk4
)

add_executable(
    derg-shell
    src/shell/main.cpp
)

target_link_libraries(
    derg-shell
    PRIVATE PkgConfig::GTK4
)