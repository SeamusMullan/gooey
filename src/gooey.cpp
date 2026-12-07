#include <gooey/gooey.hpp>

#include <SDL3/SDL.h>

#include <string>

#ifndef GOOEY_VERSION
#define GOOEY_VERSION "0.0.0-unknown"
#endif

namespace gooey {

std::string_view version() noexcept {
    return GOOEY_VERSION;
}

std::string sdl_version() {
    const int linked = SDL_GetVersion();
    return std::to_string(SDL_VERSIONNUM_MAJOR(linked)) + '.' +
           std::to_string(SDL_VERSIONNUM_MINOR(linked)) + '.' +
           std::to_string(SDL_VERSIONNUM_MICRO(linked));
}

}  // namespace gooey
