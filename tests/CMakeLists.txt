add_executable(gooey_tests
    test_gooey.cpp)

target_link_libraries(gooey_tests
    PRIVATE
        gooey::gooey
        Catch2::Catch2WithMain)

list(APPEND CMAKE_MODULE_PATH "${GOOEY_CATCH2_DIR}/extras")
include(Catch)

catch_discover_tests(gooey_tests)
