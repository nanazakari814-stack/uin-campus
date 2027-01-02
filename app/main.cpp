#include "uincampus/erreurs.hpp"
#include "uincampus/persistence.hpp"
#include "uincampus/uincampus.hpp"

#include <cassert>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <format>
#include <iostream>
#include <memory>
#include <optional>
#include <print>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

enum class Suite { Continuer, Terminer, Erreur };

// ============================================================
// TP20.19 : OPTIONS DU PROGRAMME
// ============================================================

struct Options {
  std::optional<std::filesystem::path> fichierDonnees;
  std::optional<std::filesystem::path> fichierCsv;
  bool terminer{false};
  bool erreur{false};
};

void afficherAide() {
  std::println("Usage : uin-campus [options]");
  std::println("  --version             Affiche la version");
  std::println("  --aide                Affiche cette aide");
  std::println("  --donnees FICHIER     Charge et sauvegarde les données JSON");
  std::println("  --export-csv FICHIER  Exporte les notes au format CSV");
}

[[nodiscard]] Options traiterOptions(std::span<char *> arguments) {
  Options options;

  for (std::size_t i = 1; i < arguments.size(); ++i) {
    const std::string_view option = arguments[i];

    if (option == "--version") {
      std::println("{}", uin::informationsConstruction());
      options.terminer = true;
      return options;
    }
    if (option == "--aide") {
      afficherAide();
      options.terminer = true;
      return options;
    }
    if (option == "--donnees" || option == "--export-csv") {
      if (i + 1 >= arguments.size()) {
        std::println(stderr, "Il manque le nom du fichier après {}.", option);
        options.erreur = true;
        return options;
      }
      const std::filesystem::path chemin = arguments[++i];
      if (option == "--donnees") {
        options.fichierDonnees = chemin;
      } else {
        options.fichierCsv = chemin;
      }
      continue;
    }
    std::println(stderr, "Option inconnue : {}", option);
    afficherAide();
    options.erreur = true;
    return options;
  }
  return options;
}

// ============================================================
// TP10 : MATRICULES
// ============================================================

[[nodiscard]] uin::Matricule
saisirMatricule(uin::Matricule::Generateur &generateur) {
  while (true) {
    const std::string saisie =
        uin::lireTexte("Matricule (Entrée = attribution automatique) : ");

    if (saisie.empty()) {
      auto attribue = generateur.prochain();
      std::println("Matricule attribué : {}", attribue);
      return attribue;
    }

    if (uin::Matricule::estValide(saisie)) {
      return uin::Matricule{saisie};
    }

    std::println("Format incorrect.");
    std::println("Format attendu : {}-AAAA-NNN", uin::Matricule::prefixe);
  }
}

// ============================================================
// TP12 : HERITAGE
// ============================================================

[[nodiscard]] uin::EtatCivil saisirEtatCivil() {
  return {.nom = uin::lireTexteNonVide("Nom : "),
          .prenom = uin::lireTexteNonVide("Prénom : ")};
}

[[nodiscard]] uin::Grade saisirGrade() {
  std::println("1. Assistant");
  std::println("2. Maître-assistant");
  std::println("3. Maître de conférences");
  std::println("4. Professeur");

  const int choix = uin::lireEntier("Grade (1 à 4) : ", 1, 4);

  return static_cast<uin::Grade>(choix - 1);
}

// ============================================================
// TP13 : POLYMORPHISME
// ============================================================

void afficherSignataire(std::string_view role, const uin::Personne &personne) {
  std::println("{:<26}{} ({})", role, personne.nomComplet(), personne.statut());
}

void afficherAnnuaire(std::span<const uin::Personne *const> personnes) {
  std::println("\n{:=<64}", "");
  std::println("ANNUAIRE ({} personnes)", personnes.size());
  std::println("{:=<64}", "");

  for (const uin::Personne *personne : personnes) {
    std::println("{:<26}{}", personne->statut(), personne->nomComplet());
  }
}

// ============================================================
// RELEVES DE NOTES
// ============================================================

void afficherReleve(const uin::Etudiant &etudiant,
                    const uin::Enseignant &responsable,
                    const uin::Administratif &agent) {
  std::println("\n{:=<72}", "");
  std::println("RELEVE DE NOTES — {} ({})", etudiant.nomComplet(),
               etudiant.matricule());
  std::println("{:=<72}", "");

  std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}", "Code", "Intitulé", "Coef",
               "Crédits", "Note", "Statut");

  std::println("{:-<72}", "");

  for (const auto &resultat : etudiant.resultats()) {
    const auto &ue = resultat.ue;
    const auto &note = resultat.note;

    std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}", ue->code(),
                 ue->intitule(), ue->coefficient(), ue->credits(), note,
                 note.estValidante() ? "Validée" : "Non validée");
  }

  std::println("{:-<72}", "");

  if (!etudiant.resultats().empty()) {
    const auto &meilleur = etudiant.meilleurResultat();

    std::println("Moyenne : {:.2f}", uin::arrondir(etudiant.moyenne()));

    std::println("Crédits : {} / {}", etudiant.creditsObtenus(),
                 etudiant.creditsInscrits());

    std::println("Mention : {}", etudiant.mention());

    std::println("Meilleur résultat : {} ({:.2f})", meilleur.ue->code(),
                 meilleur.note);
  }

  std::println("{:-<72}", "");

  afficherSignataire("Visa du responsable :", responsable);
  afficherSignataire("Établi par :", agent);
}

// ============================================================
// CLASSEMENT
// ============================================================

void afficherClassement(const uin::Promotion &promotion,
                        const uin::Enseignant &responsable) {
  std::println("\n{:=<72}", "");
  std::println("CLASSEMENT — {}", promotion.nom());

  std::println("Responsable : {} ({})", responsable.nomComplet(),
               responsable.grade());

  std::println("{:=<72}", "");

  const auto classement = promotion.classement();

  if (classement.empty()) {
    std::println("Aucun étudiant avec des résultats.");
    return;
  }

  for (const auto &ligne : classement) {
    const auto *etudiant = ligne.etudiant;

    std::println("{}. {} ({}) — Moyenne : {:.2f} — Mention : {}", ligne.rang,
                 etudiant->nomComplet(), etudiant->matricule(),
                 uin::arrondir(etudiant->moyenne()), etudiant->mention());
  }
}

// ============================================================
// TP13 ET TP14.20 : MODES D'EVALUATION
// ============================================================

[[nodiscard]]
std::shared_ptr<const uin::ModeEvaluation> saisirModeEvaluation() {
  std::println("\nMode d'évaluation :");
  std::println("1. Examen seul");
  std::println("2. Contrôle continu + examen");
  std::println("3. Moyenne de devoirs");

  std::unique_ptr<uin::ModeEvaluation> mode;

  switch (uin::lireEntier("Choix (1 à 3) : ", 1, 3)) {
  case 1:
    mode = std::make_unique<uin::ExamenSeul>();
    break;

  case 2: {
    const int pourcentage =
        uin::lireEntier("Poids du contrôle continu en % (10 à 90) : ", 10, 90);

    mode = std::make_unique<uin::ControleContinuEtExamen>(pourcentage / 100.0);

    break;
  }

  default: {
    const int nombre = uin::lireEntier("Nombre de devoirs (2 à 10) : ", 2, 10);

    mode = std::make_unique<uin::MoyenneDesDevoirs>(nombre);

    break;
  }
  }

  return std::shared_ptr<const uin::ModeEvaluation>(std::move(mode));
}

// ============================================================
// TP14.20 : CREATION DES UE DANS UN SEMESTRE
// ============================================================

[[nodiscard]]
std::shared_ptr<const uin::UE> saisirUE(uin::Semestre &semestre, int numero) {
  std::println("\nUE {}", numero);

  std::string code = uin::lireTexteNonVide("Code : ");

  std::string intitule = uin::lireTexteNonVide("Intitulé : ");

  const int credits = uin::lireEntier("Crédits (1 à 30) : ", 1, 30);

  const int coefficient =
      uin::lireEntier("Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);

  const double coef = coefficient == 0 ? static_cast<double>(credits)
                                       : static_cast<double>(coefficient);

  auto evaluation = saisirModeEvaluation();

  uin::UE ue{std::move(code), std::move(intitule), credits, coef,
             std::move(evaluation)};

  return semestre.ajouterUE(std::move(ue));
}

// ============================================================
// NOTES FINALES
// ============================================================

[[nodiscard]]
uin::Note saisirNoteFinale(const uin::UE &ue) {
  const auto &evaluation = ue.evaluation();

  std::vector<uin::Note> epreuves;

  epreuves.reserve(evaluation.nombreEpreuves());

  for (std::size_t k = 0; k < evaluation.nombreEpreuves(); ++k) {
    const std::string message =
        std::format("{} — {} : ", ue.code(), evaluation.libelleEpreuve(k));

    epreuves.emplace_back(uin::lireNote(message));
  }

  return evaluation.noteFinale(epreuves);
}

// ============================================================
// TP14.20 : AFFICHAGE DU SEMESTRE
// ============================================================

void afficherSemestre(const uin::Semestre &semestre) {
  std::println("\n========== PROGRAMME DU SEMESTRE ==========");

  for (const auto &ue : semestre.ues()) {
    std::println("{:<10} {:<30} Crédits : {:<3} Coef : {:<5} Evaluation : {}",
                 ue->code(), ue->intitule(), ue->credits(), ue->coefficient(),
                 ue->evaluation().description());
  }

  std::println("Total des crédits : {}", semestre.totalCredits());
}

} // namespace

// ============================================================
// PROGRAMME PRINCIPAL
// ============================================================

int main(int argc, char *argv[]) {
  const Options options =
      traiterOptions(std::span{argv, static_cast<std::size_t>(argc)});

  if (options.erreur)
    return EXIT_FAILURE;
  if (options.terminer)
    return EXIT_SUCCESS;

  try {
    std::println("UIN-Campus {} — Gestion universitaire\n", uin::version());

    std::optional<uin::DonneesUIN> donnees;

    // Charger les données existantes si --donnees est fourni.
    if (options.fichierDonnees &&
        std::filesystem::exists(*options.fichierDonnees)) {
      std::println("Chargement des données...");
      donnees.emplace(uin::charger(*options.fichierDonnees));
      std::println("Données chargées avec succès.");
    } else {
      // PROMOTION
      uin::Promotion promotion{uin::lireTexteNonVide("Nom de la promotion : ")};

      // RESPONSABLE PEDAGOGIQUE
      std::println("\n===== RESPONSABLE PEDAGOGIQUE =====");
      auto etatCivilResponsable = saisirEtatCivil();
      const auto gradeResponsable = saisirGrade();
      uin::Enseignant responsable{std::move(etatCivilResponsable),
                                  gradeResponsable,
                                  uin::lireTexteNonVide("Spécialité : ")};

      // AGENT ADMINISTRATIF
      std::println("\n===== AGENT DE SCOLARITE =====");
      uin::Administratif agent{saisirEtatCivil(), "Scolarité",
                               uin::lireTexteNonVide("Fonction : ")};

      // SEMESTRE ET UE
      uin::Semestre semestre{uin::lireTexteNonVide("Libellé du semestre : ")};
      const int nbUE = uin::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);
      for (int i = 1; i <= nbUE; ++i) {
        try {
          (void)saisirUE(semestre, i);
        } catch (const uin::ConflitDonnees &e) {
          std::println(stderr, "UE ignorée : {}", e.what());
          --i;
        }
      }
      afficherSemestre(semestre);

      // ETUDIANTS ET RESULTATS
      uin::Matricule::Generateur generateur{2026};
      const int nbEtudiants =
          uin::lireEntier("Nombre d'étudiants (1 à 200) : ", 1, 200);
      for (int i = 1; i <= nbEtudiants; ++i) {
        std::println("\n===== ETUDIANT {} / {} =====", i, nbEtudiants);
        uin::Matricule matricule = saisirMatricule(generateur);
        uin::Etudiant etudiant{{.matricule = std::move(matricule),
                                .nom = uin::lireTexteNonVide("Nom : "),
                                .prenom = uin::lireTexteNonVide("Prénom : ")}};
        for (const auto &ue : semestre.ues()) {
          const uin::Note note = saisirNoteFinale(*ue);
          etudiant.enregistrerResultat(ue, note);
        }
        try {
          promotion.inscrire(std::move(etudiant));
          std::println("Étudiant inscrit avec succès.");
        } catch (const uin::ConflitDonnees &e) {
          std::println(stderr, "Inscription refusée : {}", e.what());
        }
      }

      donnees.emplace(uin::DonneesUIN{std::move(semestre), std::move(promotion),
                                      std::move(responsable), std::move(agent),
                                      std::move(generateur)});
    }

    // SAUVEGARDE JSON
    if (options.fichierDonnees) {
      uin::sauvegarder(*donnees, *options.fichierDonnees);
      std::println("Sauvegarde effectuée dans : {}",
                   options.fichierDonnees->string());
    }

    // EXPORT CSV
    if (options.fichierCsv) {
      uin::exporterNotesCsv(donnees->promotion, *options.fichierCsv);
      std::println("Export CSV effectué dans : {}",
                   options.fichierCsv->string());
    }

    // AFFICHAGE DES RESULTATS
    afficherSemestre(donnees->semestre);
    std::println("\nNombre d'étudiants inscrits : {}",
                 donnees->promotion.effectif());
    for (const auto &etudiant : donnees->promotion.etudiants()) {
      afficherReleve(etudiant, donnees->responsable, donnees->agent);
    }

    afficherClassement(donnees->promotion, donnees->responsable);

    std::vector<const uin::Personne *> annuaire{&donnees->responsable,
                                                &donnees->agent};
    for (const auto &etudiant : donnees->promotion.etudiants()) {
      annuaire.push_back(&etudiant);
    }
    afficherAnnuaire(annuaire);

  } catch (const uin::SaisieInterrompue &e) {
    std::println(stderr, "\n{}", e.what());
    return 2;
  } catch (const uin::ErreurUIN &e) {
    std::println(stderr, "Erreur : {}", e.what());
    return EXIT_FAILURE;
  } catch (const std::exception &e) {
    std::println(stderr, "Erreur inattendue : {}", e.what());
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
