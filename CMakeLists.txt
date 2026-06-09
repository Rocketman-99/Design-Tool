cmake_minimum_required(VERSION 3.20)
project(DesignTool LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(DT_BUILD_TESTS "Build unit tests" ON)
option(DT_BUILD_GUI   "Build the Qt6 + OpenCASCADE desktop GUI" OFF)

# --- Core library: command/registry/journal layer ---------------------------
# Pure C++17, no external dependencies. This is the shared backbone that both
# the GUI and the AI copilot drive.
add_library(dt_core
    src/core/Document.cpp
    src/core/CommandRegistry.cpp
    src/command/FeatureCommand.cpp
    src/command/BuiltinCommands.cpp
)
target_include_directories(dt_core PUBLIC src)

# --- Tests ------------------------------------------------------------------
if(DT_BUILD_TESTS)
    enable_testing()
    add_executable(core_tests tests/core_tests.cpp)
    target_link_libraries(core_tests PRIVATE dt_core)
    add_test(NAME core_tests COMMAND core_tests)
endif()

# --- Desktop GUI (OFF by default) -------------------------------------------
# Requires Qt6 and OpenCASCADE on the build host. See src/ui/README.md.
if(DT_BUILD_GUI)
    message(STATUS "GUI build requested -- see src/ui/README.md for setup")
    # find_package(Qt6 REQUIRED COMPONENTS Widgets OpenGLWidgets)
    # find_package(OpenCASCADE REQUIRED)
    # add_subdirectory(src/ui)   # TODO: implement viewport + copilot panel
endif()
