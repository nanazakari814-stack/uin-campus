# Génération du fichier de configuration
configure_file(
    config.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/uincampus/config.hpp
    @ONLY
)

# Bibliothèque principale
add_library(uincampus_core
    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
    carte_campus.cpp
    note.cpp
    ue.cpp
    etudiant.cpp
    tableau_notes.cpp
    promotion.cpp
    examen.cpp
    matricule.cpp
    matrice.cpp
    personne.cpp
    enseignant.cpp
    administratif.cpp
    notificateur.cpp
    evaluation.cpp
    filiere.cpp
    departement.cpp
    semestre.cpp
    import_notes.cpp
    notes_csv.cpp
    persistence.cpp
)

# Alias de la bibliothèque
add_library(uin::core ALIAS uincampus_core)

# Répertoires des fichiers d'en-tête
target_include_directories(uincampus_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_BINARY_DIR}/generated
)

# Options de compilation
target_link_libraries(uincampus_core
    PUBLIC
        uincampus_options
    PRIVATE
        nlohmann_json::nlohmann_json
)


