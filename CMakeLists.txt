cmake_minimum_required(VERSION 3.16)
project(ec327_battleship CXX)
include(FetchContent)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------------------------------------
# provided/ — staff code. You never edit this, and you never add to this list.
# ---------------------------------------------------------------------------
add_library(provided STATIC
  provided/util.cpp
  provided/tcp_line_client.cpp
  provided/practice_match.cpp
)
target_include_directories(provided PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/provided)

# ---------------------------------------------------------------------------
# engine/ — BY HAND.
#
# Add every .cpp file you write to this one list. Do NOT list main.cpp here:
# it is the composition root and belongs to the app only, never to the tests.
# ---------------------------------------------------------------------------
set(ENGINE_SOURCES
  # engine/fleet.cpp
  # engine/ascii_view.cpp
  # ... add yours here

  engine/board.cpp
  engine/ships.cpp
  engine/engine.cpp
  engine/game_state.cpp
  engine/remote_match.cpp
  engine/random_targeting.cpp
  engine/random.cpp
  engine/smart.cpp
  engine/ascii_view.cpp
  engine/smart_targeting.cpp
)

add_executable(battleship engine/main.cpp ${ENGINE_SOURCES})
target_include_directories(battleship PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/engine)
target_link_libraries(battleship PRIVATE provided)

# ---------------------------------------------------------------------------
# ui/ — AGENT ZONE. Wire your graphical view in here when you get to pass 3.
# Uncomment these when you have sources to build, and name the UI library you
# chose. This is also where third-party HTTP and JSON libraries go for
# CloudStore — the only place in the project they are allowed.
# ---------------------------------------------------------------------------
set(BUILD_GRAPHICS ON)
if (UNIX AND NOT APPLE)
	find_package(X11 QUIET)
	if (NOT X11_FOUND)
		set(BUILD_GRAPHICS OFF)
		message(STATUS "No X11 found, building without the graphical view")
	endif()
endif()

if (BUILD_GRAPHICS)
	find_package(raylib 5.5 QUIET)
	if (NOT raylib_FOUND)
		FetchContent_Declare(raylib ...)       
		FetchContent_MakeAvailable(raylib)
	endif()

	add_library(ui STATIC ui/graphical_view.cpp)
	target_include_directories(ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/ui)
	target_link_libraries(ui PUBLIC provided raylib)
	target_link_libraries(battleship PRIVATE ui)
	target_compile_definitions(battleship PRIVATE HAVE_GRAPHICS)
endif()

add_library(ui STATIC ui/graphical_view.cpp)
target_include_directories(ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/ui)
target_link_libraries(ui PUBLIC provided raylib)
target_link_libraries(battleship PRIVATE ui)

FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(json)

FetchContent_Declare(httplib URL https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.18.3.tar.gz)
FetchContent_MakeAvailable(httplib)

target_link_libraries(battleship PRIVATE nlohmann_json::nlohmann_json httplib::httplib)

# ---------------------------------------------------------------------------
# tests/ — BY HAND. Add every test file you write to this list.
# ---------------------------------------------------------------------------
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(unit_tests
  tests/example_test.cpp
  tests/ships_test.cpp
  tests/board_test.cpp
  tests/random_targeting_test.cpp
  tests/gs_test.cpp
  tests/rm_test.cpp
  tests/placement_test.cpp
  tests/in_memory_store_test.cpp
  # ... add yours here
  ${ENGINE_SOURCES}
)
target_include_directories(unit_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/engine)
target_link_libraries(unit_tests PRIVATE provided gtest gtest_main nlohmann_json::nlohmann_json httplib::httplib)

# Some machines have a different gtest version under /usr/local/include, which
# Apple clang searches BEFORE -isystem paths — shadowing FetchContent's headers
# and breaking the link with a signature mismatch. Marking gtest's interface
# includes non-SYSTEM makes them plain -I, which clang searches first.
set_target_properties(gtest gtest_main PROPERTIES
  INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "")

include(GoogleTest)
gtest_discover_tests(unit_tests)
