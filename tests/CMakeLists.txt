file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(lucky-logic-tests ${TEST_SOURCES} "PayoutTests.cpp")
target_compile_features(lucky-logic-tests PRIVATE cxx_std_17)
target_link_libraries(lucky-logic-tests PRIVATE lucky-logic doctest::doctest)

# add_test(NAME logic COMMAND lucky-logic-tests)

##With the line `add_test...`, CTest sees only a single test (“logic”) that runs the entire executable. 
##It will be marked as either green or red in its entirety, without providing details for each individual case.

# One CTest entry per doctest TEST_CASE (shown in Visual Studio's Test Explorer)
list(APPEND CMAKE_MODULE_PATH "${doctest_SOURCE_DIR}/scripts/cmake")
include(doctest)
doctest_discover_tests(lucky-logic-tests)