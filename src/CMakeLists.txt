# The gooey library target. Its type is chosen by GOOEY_BUILD_SHARED so the
# same sources produce either a static or a shared binary.

if(GOOEY_BUILD_SHARED)
    add_library(gooey SHARED)
else()
    add_library(gooey STATIC)
endif()

add_library(gooey::gooey ALIAS gooey)

target_sources(gooey
    PRIVATE gooey.cpp)

target_include_directories(gooey
    PUBLIC
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")

# SDL3 is PUBLIC: the public API may hand out SDL types, and a consumer of a
# static gooey must link SDL3 anyway. The warnings target is build-only, so the
# installed export never references it.
target_link_libraries(gooey
    PRIVATE $<BUILD_INTERFACE:gooey_warnings>
    PUBLIC  ${GOOEY_SDL3_TARGET})

target_compile_definitions(gooey
    PRIVATE GOOEY_VERSION="${PROJECT_VERSION}")

set_target_properties(gooey PROPERTIES
    OUTPUT_NAME gooey
    VERSION "${PROJECT_VERSION}"
    SOVERSION "${PROJECT_VERSION_MAJOR}"
    WINDOWS_EXPORT_ALL_SYMBOLS ON)
