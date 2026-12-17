cmake_minimum_required(VERSION 3.19)

project(NewScrum LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)

add_library(board_lib
    src/board.cpp
)

target_include_directories(board_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(BUILD_TESTING)

    include(FetchContent)

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )

    FetchContent_MakeAvailable(googletest)

    add_subdirectory(tests)

endif()

add_subdirectory(GUI)
