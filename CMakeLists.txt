cmake_minimum_required(VERSION 3.20)
project(bond_ad CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Path to the ClangEnzyme plugin. Must be loaded by a matching Clang (see
# CMakePresets.json), and the pass only runs when optimization is enabled.
set(ENZYME_PLUGIN "${CMAKE_SOURCE_DIR}/lib/ClangEnzyme-22.dylib"
    CACHE FILEPATH "Path to the ClangEnzyme plugin")

if(NOT EXISTS "${ENZYME_PLUGIN}")
  message(FATAL_ERROR "ClangEnzyme plugin not found at: ${ENZYME_PLUGIN}")
endif()

# The bond pricer contains the __enzyme_autodiff call, so this translation unit
# must be compiled with the plugin loaded and at -O2 or higher.
add_library(bondpricer STATIC src/bondpricer.cpp)
target_include_directories(bondpricer PUBLIC src)
target_compile_options(bondpricer PRIVATE -O2 -fplugin=${ENZYME_PLUGIN})

enable_testing()

add_executable(test_bondpricer tests/test_bondpricer.cpp)
target_link_libraries(test_bondpricer PRIVATE bondpricer)
add_test(NAME bondpricer COMMAND test_bondpricer)
