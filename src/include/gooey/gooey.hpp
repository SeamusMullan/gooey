#pragma once

// Public API of gooey, a UI library built on SDL3.
//
// Keep this header free of SDL types until the API needs them; a consumer that
// only links gooey should not have to think about SDL.

#include <string>
#include <string_view>

namespace gooey {

/// The gooey library version, for example "0.1.0".
[[nodiscard]] std::string_view version() noexcept;

/// The version of the SDL3 library gooey is linked against, for example "3.4.22".
[[nodiscard]] std::string sdl_version();

}  // namespace gooey
