cmake_minimum_required(VERSION 3.28)
project(BallEscape LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System Audio)

add_library(board src/board.cpp)
add_library(game src/game.cpp)
target_include_directories(board PUBLIC include)
target_include_directories(game PUBLIC include)
target_link_libraries(board PUBLIC SFML::Graphics)
target_link_libraries(game PUBLIC board SFML::Graphics SFML::Audio)

add_executable(ballescape src/main.cpp)
target_link_libraries(ballescape PRIVATE game)
