# Sioc - simple inversion of control container
# /

###############################################################################
### General cmake settings
###############################################################################
cmake_minimum_required(VERSION 3.19)
project(Sioc VERSION 5.0)

###############################################################################
### Compiler settings
###############################################################################

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# all warnings, for the tests and the check
add_library(SiocWarnings INTERFACE)
target_compile_options(SiocWarnings INTERFACE
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<CXX_COMPILER_ID:GNU>:-Wall>
    $<$<CXX_COMPILER_ID:GNU>:-Wextra>
)

###############################################################################
### What is to build
###############################################################################

add_subdirectory(external)
add_subdirectory(Sioc)
add_subdirectory(test)
add_subdirectory(check)
