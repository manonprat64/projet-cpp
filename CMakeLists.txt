# Version minimale de CMake requise

cmake_minimum_required(VERSION 3.16)

# Nom du projet det langage utilisé
project(BallEscapeAudio LANGUAGES CXX)

# Choix du standard C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 

# Répertoire des headers .hpp
include_directories(include)

# Recherche de SFML (compatible SFML 2.5/2.6 et SFML 3)
find_package(SFML 2.5 COMPONENTS graphics window system audio QUIET)
if(NOT SFML_FOUND)
    find_package(SFML 3 COMPONENTS Graphics Window System Audio REQUIRED)
endif()

# Création de l'exécutable à partir des fichiers sources
file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(app ${SOURCES})

# Liaison avec SFML
if(TARGET sfml-graphics)
    target_link_libraries(app PRIVATE sfml-graphics sfml-window sfml-system sfml-audio)
else()
    target_link_libraries(app PRIVATE SFML::Graphics SFML::Window SFML::System SFML::Audio)
endif()