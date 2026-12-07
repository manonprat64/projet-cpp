cmake_minimum_required(VERSION 3.28)
project(Ball Escape LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_library(board src/goard.cpp)
add_library(game src/game.cpp)

add_executable(ballescape src/main.cpp)

target link libraries(ballescape PRIVATE board)
target link libraries(ballescape PRIVATE game)