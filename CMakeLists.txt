cmake_minimum_required(VERSION 3.20)
project(raymc C)

set(CMAKE_C_STANDARD 11) #no rust no respect :( - hulisuis

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

find_package(raylib QUIET)

if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5        # check github.com/raysan5/raylib/releases for newer
        GIT_SHALLOW 1
    )
    FetchContent_MakeAvailable(raylib)
endif()

add_executable(raymc main.c)
target_link_libraries(raymc PRIVATE raylib)