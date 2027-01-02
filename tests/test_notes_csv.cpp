#include "uincampus/notes_csv.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>
#include <filesystem>

int main()
{
    const std::filesystem::path chemin = "test_notes.csv";

    try {
        // 1. Écrire trois notes valides.
        std::vector<uin::NoteCsv> notes = {
            {"UIN-2026-001", "Aïssata Moussa", "INF201", 14.5},
            {"UIN-2026-002", "Issa \"le major\" Hama", "INF201", 17.0},
            {"UIN-2026-003", "Mariama Issoufou", "INF201", 9.75}
        };

        uin::ecrireCsv(chemin, notes);

        // 2. Ajouter trois lignes invalides.
        {
            std::ofstream ajout(chemin, std::ios::app);

            if (!ajout) {
                throw std::runtime_error("Impossible d'ouvrir le fichier");
            }

            ajout
                << "UIN-2026-004;Hawa Souley;INF201;abc\n"
                << "UIN-2026-005;\"Abdou;INF201;12\n"
                << "UIN-2026-006;Ibrahim Garba;INF201\n";
        }

        // 3. Relire le fichier.
        uin::ResultatLecture resultat = uin::lireCsv(chemin);

        std::cout << "Nombre de notes valides : "
                  << resultat.notes.size() << '\n';

        std::cout << "Nombre d'erreurs : "
                  << resultat.erreurs.size() << '\n';

        for (const std::string& erreur : resultat.erreurs) {
            std::cout << erreur << '\n';
        }

        // 4. Vérifier les résultats attendus.
        if (resultat.notes.size() != 3 ||
            resultat.erreurs.size() != 3) {
            throw std::runtime_error("Le test a échoué");
        }

        std::cout << "\nTEST RÉUSSI\n";

        std::filesystem::remove(chemin);

        return 0;
    }
    catch (const std::exception& erreur) {
        std::cerr << "ERREUR : " << erreur.what() << '\n';
        return 1;
    }
}
