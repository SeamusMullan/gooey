# Gooey

A UI library built on top of SDL3, made for efficient, customizable UI in desktop applications.

## Using gooey in another project

**Option 1**: Add gooey as a submodule and add `add_subdirectory(<your submodules dir>/gooey)` to your CMakeLists.txt file
**Option 2**: use `FetchContent_Declare`, then add `target_link_libraries(<your-target> PRIVATE gooey::gooey)`.

There's probably other ways to do this, but this is all i know.

## Preinstalled / System SDL3

To use a preinstalled package instead, configure with `-DGOOEY_VENDOR_SDL3=OFF` and you can use your system's SDL3.

Then you can run `cmake --install build/release`, and include `find_package(gooey 0.1 REQUIRED)` in your project.

## Requirements

CMake 3.28 or newer, Ninja, and a C++20 compiler.

## Building

    just all          configure, build and test the dev preset
    just configure    configure only
    just build        build in parallel
    just test         run the test suite
    just PRESET=release build
    just JOBS=4 build

## Layout

    src/            library sources and public headers (src/include/gooey/)
    tests/          Catch2 test suite
    submodules/     SDL3 and Catch2 checkouts
    assets/         runtime assets (fonts, themes, icons)
    cmake/          package config template
