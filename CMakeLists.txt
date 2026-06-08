cmake_minimum_required(VERSION 3.16)

project(sipm
    VERSION 0.1.0
    DESCRIPTION "SiPM characterisation library for ePIC (IV/DCR/gain, breakdown)"
    LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Standard / output
# ---------------------------------------------------------------------------
# C++20 is required by MIST v1.0.0 (std::floating_point / std::numbers /
# std::format), pulled in via mist::mist and mist::hep.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

option(SIPM_BUILD_EXAMPLES "Build the example apps under macros/examples" ON)

# ---------------------------------------------------------------------------
# Dependencies
#   - ROOT: the analysis substrate (graphs, histograms, fits, I/O).
#   - mist:     ROOT-free C++ primitives (logger, algorithms).        [Nikolajal/mist]
#   - mist-hep: ROOT-backed helpers on top of mist (graph transforms,  [Nikolajal/mist-hep]
#               fit-function factories, stats). sipm inherits both.
#
# mist / mist-hep are pulled via FetchContent. For an offline / local build,
# override the source dirs, e.g.:
#   cmake -B build -DFETCHCONTENT_SOURCE_DIR_MIST=/path/to/mist \
#                  -DFETCHCONTENT_SOURCE_DIR_MIST-HEP=/path/to/mist-hep
# ---------------------------------------------------------------------------
find_package(ROOT 6.24 REQUIRED COMPONENTS Core Hist Graf Gpad MathCore)

include(FetchContent)

FetchContent_Declare(mist
    GIT_REPOSITORY https://github.com/Nikolajal/mist
    GIT_TAG        v1.0.0)      # pinned to the first stable mist release
FetchContent_Declare(mist-hep
    GIT_REPOSITORY https://github.com/Nikolajal/mist-hep
    GIT_TAG        v1.0.0)      # sibling release, cut alongside mist v1.0.0
# Order matters: mist-hep detects an already-present mist::mist target.
FetchContent_MakeAvailable(mist mist-hep)

# ---------------------------------------------------------------------------
# libsipm
# ---------------------------------------------------------------------------
add_library(sipm STATIC
    src/io.cxx
    src/fit.cxx
    src/graph.cxx)
add_library(sipm::sipm ALIAS sipm)

target_include_directories(sipm PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)

target_link_libraries(sipm PUBLIC
    mist::mist
    mist::hep
    ROOT::Core ROOT::Hist ROOT::Graf ROOT::Gpad ROOT::MathCore)

# ---------------------------------------------------------------------------
# Examples (thin drivers that link libsipm)
# ---------------------------------------------------------------------------
if(SIPM_BUILD_EXAMPLES)
    file(GLOB SIPM_EXAMPLES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/macros/examples/*.cxx)
    foreach(example ${SIPM_EXAMPLES})
        get_filename_component(name ${example} NAME_WE)
        add_executable(${name} ${example})
        target_link_libraries(${name} PRIVATE sipm::sipm)
    endforeach()
endif()
