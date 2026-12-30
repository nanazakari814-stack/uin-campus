#include "uincampus/erreurs.hpp"
#include "uincampus/uincampus.hpp"

#include <cassert>
#include <cstdlib>
#include <exception>
#include <format>
#include <iostream>
#include <memory>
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
// OPTIONS DU PROGRAMME
// ============================================================

void afficherAide() {
  std::println("Usage : uin-campus [--version] [--aide]");
  std::println("  --version  affiche la version");
  std::println("  --aide     affiche cette aide");
}

[[nodiscard]] Suite traiterOptions(std::span<char *> arguments) {
  if (arguments.size() <= 1) {
    return Suite::Continuer;
  }

  for (const std::string_view option : arguments.subspan(1)) {
    if (option == "--version") {
      std::println("{}", uin::informationsConstruction());
      return Suite::Terminer;
    }

    if (option == "--aide") {
      afficherAide();
      return Suite::Terminer;
    }

    std::println(stderr, "Option inconnue : {}", option);
    afficherAide();
    return Suite::Erreur;
  }

  return Suite::Continuer;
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
// TP11 : LITTERAL PERSONNALISE _note
// ============================================================

void testerLitteralNote() {
  using namespace uin::litteraux;

  assert(14.5_note < 16_note);

  std::println("\n========== TEST DU LITTERAL ==========");
  std::println("14.5_note < 16_note : OK");
}

// ============================================================
// TP11 : MATRICES
// ============================================================

void testerMatrices() {
  std::println("\n========== TP11 : MATRICES ==========");

  const Matrice notes{{12.0, 15.0, 9.0},
                      {14.0, 11.0, 16.0},
                      {8.0, 10.0, 12.0},
                      {17.0, 13.5, 15.0}};

  const Matrice coefficients{{4.0}, {3.0}, {2.0}};

  constexpr double sommeCoefficients = 9.0;

  const Matrice moyennes = (notes * coefficients) * (1.0 / sommeCoefficients);

  std::println("Notes des étudiants :");
  std::cout << notes;

  std::println("\nCoefficients :");
  std::cout << coefficients;

  std::println("\nMoyennes pondérées :");
  std::cout << moyennes;
}

// ============================================================
// TP10 : PLANNING DES EXAMENS
// ============================================================

void testerPlanningExamens() {
  std::println("\n========== TP10 : PLANNING DES EXAMENS ==========");

  std::vector<uin::Examen> examens;

  const auto tenter = [&examens](std::string code, std::string salle,
                                 uin::Examen::Creneau creneau) {
    try {
      examens.push_back(
          uin::Examen::planifier(std::move(code), std::move(salle), creneau));
    } catch (const std::exception &e) {
      std::println("Refusé : {}", e.what());
    }
  };

  tenter("INF201", "Amphi A",
         {.jour = 1, .debutMinutes = 8 * 60, .dureeMinutes = 120});

  tenter("INF203", "Amphi A",
         {.jour = 1, .debutMinutes = 9 * 60, .dureeMinutes = 90});

  tenter("MAT201", "Salle 12",
         {.jour = 1, .debutMinutes = 9 * 60, .dureeMinutes = 90});

  tenter("PHY201", "Salle 12",
         {.jour = 7, .debutMinutes = 9 * 60, .dureeMinutes = 90});

  tenter("ANG201", "Salle 12",
         {.jour = 2, .debutMinutes = 18 * 60, .dureeMinutes = 120});

  std::println("\nExamens planifiés : {}", uin::Examen::nombrePlanifies());

  for (std::size_t i = 0; i < examens.size(); ++i) {
    for (std::size_t j = i + 1; j < examens.size(); ++j) {
      if (seChevauchent(examens[i], examens[j])) {
        std::println("Conflit en {} : {} et {}", examens[i].salle(),
                     examens[i].codeUE(), examens[j].codeUE());
      }
    }
  }
}

// ============================================================
// TP14.19 : DEPARTEMENTS ET FILIERES
// ============================================================

void testerDepartementsEtFilieres() {
  std::println("\n========== TP14.19 : DEPARTEMENTS ET FILIERES ==========");

  auto departement = uin::Departement::creer("Informatique");

  auto enseignant1 = std::make_shared<const uin::Enseignant>(
      uin::EtatCivil{.nom = "Diallo", .prenom = "Moussa"},
      uin::Grade::Professeur, "Informatique");

  auto enseignant2 = std::make_shared<const uin::Enseignant>(
      uin::EtatCivil{.nom = "Issoufou", .prenom = "Amina"},
      uin::Grade::MaitreAssistant, "Réseaux");

  auto responsable1 = departement->recruter(enseignant1);

  auto responsable2 = departement->recruter(enseignant2);

  departement->ouvrirFiliere("Génie logiciel", responsable1);

  departement->ouvrirFiliere("Réseaux et télécommunications", responsable2);

  std::println("{}", departement->afficher());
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
  switch (traiterOptions(std::span{argv, static_cast<std::size_t>(argc)})) {
  case Suite::Terminer:
    return EXIT_SUCCESS;

  case Suite::Erreur:
    return EXIT_FAILURE;

  case Suite::Continuer:
    break;
  }

  try {
    std::println("UIN-Campus {} — Gestion universitaire\n", uin::version());

    // PROMOTION

    const std::string nomPromotion =
        uin::lireTexteNonVide("Nom de la promotion : ");

    uin::Promotion promotion{nomPromotion};

    // TP12 : RESPONSABLE PEDAGOGIQUE

    std::println("\n===== RESPONSABLE PEDAGOGIQUE =====");

    auto etatCivilResponsable = saisirEtatCivil();
    const auto gradeResponsable = saisirGrade();

    const uin::Enseignant responsable{std::move(etatCivilResponsable),
                                      gradeResponsable,
                                      uin::lireTexteNonVide("Spécialité : ")};

    // TP12 : AGENT ADMINISTRATIF

    std::println("\n===== AGENT DE SCOLARITE =====");

    const uin::Administratif agent{saisirEtatCivil(), "Scolarité",
                                   uin::lireTexteNonVide("Fonction : ")};

    // TP14.20 : SEMESTRE ET UE PARTAGEES

    uin::Semestre semestre{uin::lireTexteNonVide("Libellé du semestre : ")};

    const int nbUE = uin::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);

    for (int i = 1; i <= nbUE; ++i) {
      try {
        const auto ue = saisirUE(semestre, i);
        (void)ue;
      } catch (const uin::ConflitDonnees &e) {
        std::println(stderr, "UE ignorée : {}", e.what());
      }
    }

    afficherSemestre(semestre);

    // MATRICULES

    uin::Matricule::Generateur generateur{2026};

    // SAISIE DES ETUDIANTS ET DE LEURS RESULTATS

    const int nbEtudiants =
        uin::lireEntier("Nombre d'étudiants (1 à 200) : ", 1, 200);

    for (int i = 1; i <= nbEtudiants; ++i) {
      std::println("\n===== ETUDIANT {} / {} =====", i, nbEtudiants);

      uin::Matricule matricule = saisirMatricule(generateur);

      uin::Etudiant etudiant{{.matricule = std::move(matricule),
                              .nom = uin::lireTexteNonVide("Nom : "),
                              .prenom = uin::lireTexteNonVide("Prénom : ")}};

      // Les étudiants partagent les mêmes UE.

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

    // AFFICHAGE DES RESULTATS

    std::println("\nNombre d'étudiants inscrits : {}", promotion.effectif());

    for (const auto &etudiant : promotion.etudiants()) {
      afficherReleve(etudiant, responsable, agent);
    }

    // CLASSEMENT

    afficherClassement(promotion, responsable);

    // ANNUAIRE POLYMORPHE

    std::vector<const uin::Personne *> annuaire{&responsable, &agent};

    for (const auto &etudiant : promotion.etudiants()) {
      annuaire.push_back(&etudiant);
    }

    afficherAnnuaire(annuaire);

    // TP14.19 : DEPARTEMENTS ET FILIERES

    testerDepartementsEtFilieres();

    // ANCIENS TP

    testerPlanningExamens();
    testerMatrices();
    testerLitteralNote();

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
