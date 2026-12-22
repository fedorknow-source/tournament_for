cmake_minimum_required(VERSION 3.14)
project(tournament_for LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  ftxui
  GIT_REPOSITORY https://github.com
  GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

add_executable(tournament_for main.cpp)

target_link_libraries(tournament_for
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
)

