cmake_minimum_required(VERSION 3.28)
project(lucky-fortune-slot-machine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)  # doctest compatibility with recent CMake

option(LUCKY_BUILD_TESTS "Build the unit tests" ON)

# ---------- doctest (single-header test framework) ----------
if(LUCKY_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        doctest
        GIT_REPOSITORY https://github.com/doctest/doctest.git
        GIT_TAG        v2.4.11
        GIT_SHALLOW    ON
        EXCLUDE_FROM_ALL
        SYSTEM
    )
    FetchContent_MakeAvailable(doctest)
endif()

add_subdirectory(logic)

if(LUCKY_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()