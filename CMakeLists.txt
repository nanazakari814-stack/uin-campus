cmake_minimum_required(VERSION 3.25)

project(UINCampus
    VERSION 0.1.0
    DESCRIPTION "Système de gestion académique de l'UIN"
    LANGUAGES CXX
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(UIN_ACTIVER_SANITIZERS "Activer AddressSanitizer et UBSan" OFF)

# Options communes à toutes les cibles du projet
add_library(uincampus_options INTERFACE)

target_compile_features(uincampus_options INTERFACE cxx_std_23)

if(MSVC)
    target_compile_options(uincampus_options INTERFACE
        /W4 /permissive- /utf-8
    )
else()
    target_compile_options(uincampus_options INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion
    )
endif()

if(UIN_ACTIVER_SANITIZERS AND NOT MSVC)
    target_compile_options(uincampus_options INTERFACE
        -fsanitize=address,undefined -fno-omit-frame-pointer
    )
    target_link_options(uincampus_options INTERFACE
        -fsanitize=address,undefined
    )
endif()

# Bibliothèque JSON
include(FetchContent)

FetchContent_Declare(json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    SYSTEM
)

FetchContent_MakeAvailable(json)

# Sous-projets
add_subdirectory(src)
add_subdirectory(app)

# Activation des tests
enable_testing()

# ============================================================
# TESTS DU TP9
# ============================================================

add_executable(test_tableau_notes
    tests/test_tableau_notes.cpp
)

target_link_libraries(test_tableau_notes
    PRIVATE
        uin::core
)

add_test(
    NAME test_tableau_notes
    COMMAND test_tableau_notes
)

# ============================================================
# MESURES DE PERFORMANCES DU TP9
# ============================================================

add_executable(mesures_tableau_notes
    tests/mesures_tableau_notes.cpp
)

target_link_libraries(mesures_tableau_notes
    PRIVATE
        uin::core
)

# ============================================================
# TESTS DU TP15.22 : IMPORT TOUT OU RIEN
# ============================================================

add_executable(test_import_notes
    tests/test_import_notes.cpp
)

target_link_libraries(test_import_notes
    PRIVATE
        uin::core
)

add_test(
    NAME test_import_notes
    COMMAND test_import_notes
)
add_executable(test_notes_csv tests/test_notes_csv.cpp)
target_link_libraries(test_notes_csv PRIVATE uin::core)
add_test(NAME test_notes_csv COMMAND test_notes_csv)
