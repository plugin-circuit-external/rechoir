# Rechoir as a WCLAP, see docs/vst3.md in circuit-forge
cmake_minimum_required(VERSION 3.25)
project(rechoir VERSION 1.0.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")
include("${CIRCUIT_FORGE}/cmake/circuit-forge-vst3.cmake")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(BUNDLE "${CMAKE_BINARY_DIR}/rechoir.wclap")
file(GLOB sources "${ROOT}/src/*.cpp" "${ROOT}/src/ui/*.cpp")
list(REMOVE_ITEM sources "${ROOT}/src/vstentry_vst2.cpp")
add_executable(rechoir ${sources})
target_compile_definitions(rechoir PRIVATE PLUGIN_COPYRIGHT=igorski.nl PLUGIN_MAJOR_VERSION=1 PLUGIN_MINOR_VERSION=0
    PLUGIN_RELEASE_NUMBER=0 PLUGIN_BUILD_NUMBER=1)
if(EMSCRIPTEN)
    circuit_forge_vst3_editor(rechoir BUNDLE "${BUNDLE}"
        RESOURCES "${ROOT}/resource/plugin.uidesc" "${ROOT}/resource/background.png" "${ROOT}/resource/version.png")
else()
    circuit_forge_vst3_module(rechoir BUNDLE "${BUNDLE}" ID nl.igorski.rechoir SIZE 1020 600
        DESCRIPTION "Delay whose echoes are pitch shifted into a harmony that follows the tempo" FEATURES delay pitch-shifter stereo)
endif()
