cmake_minimum_required(VERSION 3.20)
project(RayTracer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# OpenMP (optional on macOS — libomp may need Homebrew)
find_package(OpenMP QUIET)
if(NOT OpenMP_CXX_FOUND)
    # Try Homebrew libomp on macOS
    if(APPLE)
        execute_process(COMMAND brew --prefix libomp OUTPUT_VARIABLE LIBOMP_PREFIX OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
        if(LIBOMP_PREFIX)
            set(OpenMP_CXX_FLAGS "-Xpreprocessor -fopenmp -I${LIBOMP_PREFIX}/include" CACHE STRING "" FORCE)
            set(OpenMP_CXX_LIB_NAMES "omp" CACHE STRING "" FORCE)
            set(OpenMP_omp_LIBRARY "${LIBOMP_PREFIX}/lib/libomp.dylib" CACHE STRING "" FORCE)
            find_package(OpenMP REQUIRED)
        else()
            message(WARNING "OpenMP not found. Install with: brew install libomp")
            message(WARNING "Building without OpenMP — rendering will be single-threaded.")
        endif()
    else()
        find_package(OpenMP REQUIRED)
    endif()
endif()

# Options
option(BUILD_TESTS "Build unit tests" ON)
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

if(ENABLE_ASAN)
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

# Compiler warnings
add_compile_options(-Wall -Wextra -Wpedantic -O2)

# ── Sources ──────────────────────────────────────────────────────────
file(GLOB_RECURSE LIB_SOURCES
    src/core/*.cpp
    src/materials/*.cpp
    src/textures/*.cpp
    src/geometry/*.cpp
    src/acceleration/*.cpp
    src/camera/*.cpp
    src/lighting/*.cpp
    src/scene/*.cpp
    src/rendering/*.cpp
    src/utils/*.cpp
)

add_library(raytracer_lib STATIC ${LIB_SOURCES})
target_include_directories(raytracer_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/third_party
)
if(OpenMP_CXX_FOUND)
    target_link_libraries(raytracer_lib PUBLIC OpenMP::OpenMP_CXX)
else()
    target_compile_definitions(raytracer_lib PUBLIC NO_OPENMP)
endif()

# ── Main executable ──────────────────────────────────────────────────
add_executable(raytracer src/main.cpp)
target_link_libraries(raytracer PRIVATE raytracer_lib)

# ── Tests ────────────────────────────────────────────────────────────
if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.14.0
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    file(GLOB TEST_SOURCES tests/*.cpp)
    add_executable(raytracer_tests ${TEST_SOURCES})
    target_link_libraries(raytracer_tests PRIVATE raytracer_lib gtest_main)
    target_include_directories(raytracer_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/third_party
    )

    include(GoogleTest)
    gtest_discover_tests(raytracer_tests)
endif()
