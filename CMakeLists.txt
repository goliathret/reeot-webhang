cmake_minimum_required(VERSION 3.25)
project(reeot_webhang LANGUAGES C CXX)

set(REEOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../reeot-ssse" CACHE PATH "The source of the game")
set(REEOT_GAME_DATA "" CACHE PATH "The folder Data of your game, only for the target extract")

add_subdirectory("${REEOT_DIR}/modding" modding)

# The mod.toml of the finished mod has no comments
set(manifest "${CMAKE_BINARY_DIR}/mod.toml")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS content/mod.toml)
file(READ content/mod.toml text)
string(REGEX REPLACE "\n[ \t]*#[^\n]*" "" text "\n${text}")
string(STRIP "${text}" text)
file(CONFIGURE OUTPUT "${manifest}" CONTENT "@text@\n" @ONLY)

# Game -> assets/
add_executable(webhang_extract EXCLUDE_FROM_ALL extract/main.cpp)
target_link_libraries(webhang_extract PRIVATE pkzlib)
add_custom_target(
  extract
  COMMAND webhang_extract "${REEOT_GAME_DATA}" assets
  WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
  VERBATIM
)

# The code of the mod and assets/ -> reeot_webhang.pkz
add_executable(webhang src/main.cpp)
target_link_libraries(webhang PRIVATE pkzlib)

reeot_add_mod(
  reeot_webhang
  SOURCES
    src/settings.cpp
    src/controls.cpp
    src/animation/hang_poses.cpp
    src/hero/hero.cpp
    src/ceiling.cpp
    src/pendulum.cpp
    src/close_up.cpp
    src/transitions.cpp
    src/hang.cpp
    src/hooks.cpp
  EXTRA "${manifest}" .
  PACK webhang assets
)