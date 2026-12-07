cmake_minimum_required(VERSION 3.28)

project(gooey
    VERSION 0.1.0
    DESCRIPTION "A UI library built on SDL3"
    HOMEPAGE_URL "https://github.com/SeamusMullan/gooey"
    LANGUAGES C CXX)

# ---------------------------------------------------------------------------
# Options
# ---------------------------------------------------------------------------
option(GOOEY_VENDOR_SDL3  "Build SDL3 from the submodules/SDL checkout"       ON)
option(GOOEY_BUILD_SHARED "Build gooey as a shared library instead of static" OFF)
option(GOOEY_INSTALL      "Generate install rules and the CMake package"      ON)

# ---------------------------------------------------------------------------
# Global settings
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        Debug Release RelWithDebInfo MinSizeRel)
endif()

include(CTest)

# ---------------------------------------------------------------------------
# Warning interface target, linked by gooey only
# ---------------------------------------------------------------------------
add_library(gooey_warnings INTERFACE)
target_compile_options(gooey_warnings INTERFACE
    $<$<CXX_COMPILER_ID:AppleClang,Clang,GNU>:-Wall;-Wextra;-Wpedantic;-Wshadow;-Werror>
    $<$<CXX_COMPILER_ID:MSVC>:/W4;/WX>)

# ---------------------------------------------------------------------------
# Dependencies
# ---------------------------------------------------------------------------
if(GOOEY_VENDOR_SDL3)
    set(GOOEY_SDL3_DIR "${CMAKE_CURRENT_SOURCE_DIR}/submodules/SDL")
    if(NOT EXISTS "${GOOEY_SDL3_DIR}/CMakeLists.txt")
        message(FATAL_ERROR
            "submodules/SDL is empty.\n"
            "Run: git submodule update --init --recursive")
    endif()

    set(SDL_SHARED           OFF CACHE BOOL "Build the SDL3 shared library")
    set(SDL_STATIC           ON  CACHE BOOL "Build the SDL3 static library")
    set(SDL_TEST_LIBRARY     OFF CACHE BOOL "Build the SDL3 test library")
    set(SDL_TESTS            OFF CACHE BOOL "Build the SDL3 test programs")
    set(SDL_DISABLE_INSTALL  ON  CACHE BOOL "Do not install SDL3")

    add_subdirectory("${GOOEY_SDL3_DIR}"
                     "${CMAKE_BINARY_DIR}/_deps/SDL"
                     EXCLUDE_FROM_ALL)
else()
    find_package(SDL3 3.2 REQUIRED)
endif()

if(GOOEY_BUILD_SHARED AND TARGET SDL3::SDL3-shared)
    set(GOOEY_SDL3_TARGET SDL3::SDL3-shared)
elseif(TARGET SDL3::SDL3-static)
    set(GOOEY_SDL3_TARGET SDL3::SDL3-static)
else()
    set(GOOEY_SDL3_TARGET SDL3::SDL3)
endif()

if(BUILD_TESTING AND PROJECT_IS_TOP_LEVEL)
    set(GOOEY_CATCH2_DIR "${CMAKE_CURRENT_SOURCE_DIR}/submodules/Catch2")
    if(NOT EXISTS "${GOOEY_CATCH2_DIR}/CMakeLists.txt")
        message(FATAL_ERROR
            "submodules/Catch2 is empty.\n"
            "Run: git submodule update --init --recursive")
    endif()

    set(CATCH_INSTALL_DOCS   OFF CACHE BOOL "Do not install Catch2 documentation")
    set(CATCH_INSTALL_EXTRAS OFF CACHE BOOL "Do not install Catch2 extras")

    add_subdirectory("${GOOEY_CATCH2_DIR}"
                     "${CMAKE_BINARY_DIR}/_deps/Catch2"
                     EXCLUDE_FROM_ALL)
endif()

# ---------------------------------------------------------------------------
# Targets
# ---------------------------------------------------------------------------
add_subdirectory(src)

if(BUILD_TESTING AND PROJECT_IS_TOP_LEVEL)
    add_subdirectory(tests)
endif()

# ---------------------------------------------------------------------------
# Install rules and the CMake package
# ---------------------------------------------------------------------------
if(GOOEY_INSTALL)
    include(GNUInstallDirs)
    include(CMakePackageConfigHelpers)

    set(GOOEY_EXPORT_PACKAGE OFF)
    if(NOT GOOEY_VENDOR_SDL3)
        set(GOOEY_EXPORT_PACKAGE ON)
    endif()

    if(GOOEY_EXPORT_PACKAGE)
        set(GOOEY_EXPORT_ARG EXPORT gooeyTargets)
    else()
        set(GOOEY_EXPORT_ARG "")
    endif()

    install(TARGETS gooey ${GOOEY_EXPORT_ARG}
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        INCLUDES DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")

    install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src/include/"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")

    if(GOOEY_EXPORT_PACKAGE)
        set(GOOEY_CMAKE_INSTALL_DIR "${CMAKE_INSTALL_LIBDIR}/cmake/gooey")

        install(EXPORT gooeyTargets
            NAMESPACE gooey::
            DESTINATION "${GOOEY_CMAKE_INSTALL_DIR}")

        configure_package_config_file(
            "${CMAKE_CURRENT_SOURCE_DIR}/cmake/gooeyConfig.cmake.in"
            "${CMAKE_CURRENT_BINARY_DIR}/gooeyConfig.cmake"
            INSTALL_DESTINATION "${GOOEY_CMAKE_INSTALL_DIR}")

        write_basic_package_version_file(
            "${CMAKE_CURRENT_BINARY_DIR}/gooeyConfigVersion.cmake"
            COMPATIBILITY SameMajorVersion)

        install(FILES
            "${CMAKE_CURRENT_BINARY_DIR}/gooeyConfig.cmake"
            "${CMAKE_CURRENT_BINARY_DIR}/gooeyConfigVersion.cmake"
            DESTINATION "${GOOEY_CMAKE_INSTALL_DIR}")
    else()
        message(STATUS
            "gooey: vendored SDL3, so no CMake package export is installed. "
            "Configure with -DGOOEY_VENDOR_SDL3=OFF to install a find_package()-able gooey.")
    endif()
endif()
