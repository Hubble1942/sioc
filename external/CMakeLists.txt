# Sioc - simple inversion of control container
# /external

# googletest sets include directories for its whole directory, which CMake 4.5 reports once author warnings are
# errors; FetchContent's functions keep the diagnostics from where they are defined, so this precedes the include
if(CMAKE_VERSION VERSION_GREATER_EQUAL 4.5)
    cmake_diagnostic(SET CMD_NON_TARGET_DIRECTIVE IGNORE)
endif()
include(FetchContent)

###############################################################################
### googletest
###############################################################################

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
)

set(gtest_force_shared_crt ON CACHE BOOL "Always use msvcrt.dll" FORCE)

FetchContent_MakeAvailable(googletest)
