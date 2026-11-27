cmake_minimum_required(VERSION 3.16)
project(chicken_catcher LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use an installed Raylib if available; otherwise fetch the pinned version.
find_package(raylib 5.5 QUIET)
if(NOT TARGET raylib)
  include(FetchContent)
  FetchContent_Declare(raylib URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(raylib)
endif()

# Build the graphical implementation as a library, separate from the demo.
add_library(chicken_view STATIC graphical_view.cpp)
target_include_directories(chicken_view PUBLIC . ../provided)
target_link_libraries(chicken_view PUBLIC raylib)

# This executable only runs the sample fixture, not the game engine.
add_executable(chicken_preview preview.cpp)
target_link_libraries(chicken_preview PRIVATE chicken_view)
