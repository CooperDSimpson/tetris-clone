cmake_minimum_required(VERSION 3.16)
project(tetris)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/release)

# Find Raylib
find_package(raylib REQUIRED)

# Include directories
include_directories(
    src
    /usr/lib/imgui
    /usr/lib/imgui/misc/cpp
    /usr/lib/rlImGui
)

# Source files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

list(APPEND SOURCES
    /usr/lib/imgui/imgui.cpp
    /usr/lib/imgui/imgui_draw.cpp
    /usr/lib/imgui/imgui_widgets.cpp
    /usr/lib/imgui/imgui_tables.cpp
    /usr/lib/imgui/misc/cpp/imgui_stdlib.cpp
    /usr/lib/rlImGui/rlImGui.cpp
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Optional: define IMGUI_API if missing (rare)
target_compile_definitions(${PROJECT_NAME} PRIVATE IMGUI_API=)



