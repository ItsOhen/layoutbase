cmake_minimum_required(VERSION 3.27)

# Use the folder name as the project name
get_filename_component(PROJECT_NAME ${CMAKE_CURRENT_SOURCE_DIR} NAME)
project(${PROJECT_NAME}
    VERSION 0.1
    DESCRIPTION "${PROJECT_NAME} layout"
)

# Set C++ standard
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Collect all .cpp files in this folder recursively
file(GLOB_RECURSE SRC "*.cpp")

# Create a shared library named after the folder
add_library(${PROJECT_NAME} SHARED ${SRC})
set_target_properties(${PROJECT_NAME} PROPERTIES PREFIX "")

# -----------------------------
# Dependencies via pkg-config
# -----------------------------
find_package(PkgConfig REQUIRED)
pkg_check_modules(deps REQUIRED IMPORTED_TARGET
    hyprland
    libdrm
    libinput
    libudev
    pangocairo
    pixman-1
    wayland-server
    xkbcommon
)

# Add include directories from pkg-config
target_include_directories(${PROJECT_NAME} PRIVATE ${deps_INCLUDE_DIRS})

# Add libraries from pkg-config
target_link_libraries(${PROJECT_NAME} PRIVATE rt ${deps_LIBRARIES})

# Add additional compile flags if any
target_compile_options(${PROJECT_NAME} PRIVATE ${deps_CFLAGS_OTHER})
