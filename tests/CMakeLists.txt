file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(lucky-logic-tests ${TEST_SOURCES})
target_compile_features(lucky-logic-tests PRIVATE cxx_std_17)
target_link_libraries(lucky-logic-tests PRIVATE lucky-logic doctest::doctest)

add_test(NAME logic COMMAND lucky-logic-tests)