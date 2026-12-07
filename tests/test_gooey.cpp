#include <catch2/catch_test_macros.hpp>

#include <gooey/gooey.hpp>

#include <string>

TEST_CASE("gooey reports a version", "[gooey]") {
    const std::string_view version = gooey::version();

    REQUIRE_FALSE(version.empty());
    CHECK(version.find('.') != std::string_view::npos);
}

TEST_CASE("gooey links against SDL3", "[gooey][sdl]") {
    const std::string sdl = gooey::sdl_version();

    REQUIRE_FALSE(sdl.empty());
    CHECK(sdl.front() == '3');
}
