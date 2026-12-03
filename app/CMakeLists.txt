# Création de l'application
add_executable(uin-campus main.cpp)

# Liaison avec la bibliothèque principale
target_link_libraries(uin-campus
    PRIVATE
        uin::core
        uincampus_options
)

# Règle d'installation
install(TARGETS uin-campus
    RUNTIME DESTINATION bin
)
