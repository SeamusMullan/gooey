PRESET := env_var_or_default('PRESET', 'dev')
JOBS := env_var_or_default('JOBS', num_cpus())

BUILD_DIR := 'build/' + PRESET

# Configure, build and test in one step.
all: test

# Configure the build tree for PRESET.
configure: submodules
    cmake --preset {{PRESET}}

# Build PRESET with JOBS parallel jobs.
build: configure
    cmake --build --preset {{PRESET}} --parallel {{JOBS}}

# Run the test suite for PRESET.
test: build
    ctest --preset {{PRESET}} --output-on-failure

# Fetch the SDL3 and Catch2 submodules.
submodules:
    git submodule update --init --recursive

# Delete the build tree for PRESET.
clean:
    rm -rf {{BUILD_DIR}}

# Delete every build tree
distclean:
    rm -rf build

[private, default]
help:
    @just --list
