file(GLOB_RECURSE LOGIC_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

add_library(lucky-logic STATIC ${LOGIC_SOURCES})

# Includes are written as "logic/Symbol.h"
target_include_directories(lucky-logic PUBLIC "${PROJECT_SOURCE_DIR}")
target_compile_features(lucky-logic PUBLIC cxx_std_17)

if(MSVC)
    target_compile_options(lucky-logic PRIVATE /W4 /utf-8)
else()
    target_compile_options(lucky-logic PRIVATE -Wall -Wextra -Wpedantic)
endif()