# Version minimale de CMake requise
cmake_minimum_required(VERSION 3.24)

# Nom du projet et langage utilisé
project(BallEscapeAudio LANGUAGES CXX)

# Choix du standard C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compilation optimisée par défaut
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

include(FetchContent)

# Recherche de SFML 3 ; si elle n'est pas installée, on la télécharge
find_package(SFML 3 COMPONENTS Graphics Window System Audio QUIET)
if(NOT SFML_FOUND)
    message(STATUS "SFML 3 n'est pas installee : telechargement")
    set(SFML_BUILD_NETWORK OFF)
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON)
    FetchContent_MakeAvailable(SFML)
endif()

# Recherche de Catch2 (tests unitaires) ; si elle n'est pas installée, on la télécharge
find_package(Catch2 3 QUIET)
if(NOT Catch2_FOUND)
    message(STATUS "Catch2 n'est pas installee : telechargement")
    FetchContent_Declare(Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.8.1
        GIT_SHALLOW ON)
    FetchContent_MakeAvailable(Catch2)
endif()

# Bibliothèque interne : toutes les classes, partagées par le programme et par les tests
add_library(ballescape STATIC src/Ball.cpp src/Ring.cpp src/NotePlayer.cpp src/Animation.cpp)
target_include_directories(ballescape PUBLIC include)
target_link_libraries(ballescape PUBLIC SFML::Graphics SFML::Window SFML::System SFML::Audio)

# Chemin du dossier assets, pour que le programme trouve la police
target_compile_definitions(ballescape PRIVATE ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets")

# Le programme
add_executable(app src/main.cpp)
target_link_libraries(app PRIVATE ballescape)

# Les tests unitaires
add_executable(test_ballescape tests/test_vect2d.cpp tests/test_ball.cpp tests/test_ring.cpp)
target_link_libraries(test_ballescape PRIVATE ballescape Catch2::Catch2WithMain)

# Affichage des avertissements du compilateur
if(NOT MSVC)
    target_compile_options(ballescape PRIVATE -Wall -Wextra)
    target_compile_options(app PRIVATE -Wall -Wextra)
    target_compile_options(test_ballescape PRIVATE -Wall -Wextra)
endif()
