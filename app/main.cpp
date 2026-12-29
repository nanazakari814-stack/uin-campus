#include "uincampus/uincampus.hpp"

#include <cassert>
#include <cstdlib>
#include <exception>
#include <format>
#include <iostream>
#include <print>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

enum class Suite { Continuer, Terminer, Erreur };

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

[[nodiscard]] uin::Matricule
saisirMatricule(uin::Matricule::Generateur &generateur) {
  while (true) {
    const std::string saisie =
        uin::lireTexte("Matricule (Entrée = attribution automatique) : ");

    if (saisie.empty()) {
      uin::Matricule attribue = generateur.prochain();

      std::println("Matricule attribué : {}", attribue);

      return attribue;
    }

    if (uin::Matricule::estValide(saisie)) {
      return uin::Matricule{saisie};
    }

    std::println("Format incorrect.");
    std::println("Format attendu : {}-AAAA-NNN (ex. {}-2026-001)",
                 uin::Matricule::prefixe, uin::Matricule::prefixe);
  }
}

// TP12 : Saisie de l'état civil d'une personne.
[[nodiscard]] uin::EtatCivil saisirEtatCivil() {
  return {
      .nom = uin::lireTexteNonVide(" Nom : "),
      .prenom = uin::lireTexteNonVide(" Prénom : "),
  };
}

// TP12 : Saisie du grade de l'enseignant.
[[nodiscard]] uin::Grade saisirGrade() {
  std::println(" 1. Assistant");
  std::println(" 2. Maître-assistant");
  std::println(" 3. Maître de conférences");
  std::println(" 4. Professeur");

  return static_cast<uin::Grade>(uin::lireEntier(" Grade (1 à 4) : ", 1, 4) -
                                 1);
}

// TP12 : Affichage d'une personne signataire.
void afficherSignataire(std::string_view role, const uin::Personne &personne) {
  std::println("{:<26}{}", role, personne.nomComplet());
}

// TP12 : Le relevé reçoit maintenant le responsable et l'agent.
void afficherReleve(const uin::Etudiant &etudiant,
                    const uin::Enseignant &responsable,
                    const uin::Administratif &agent) {
  std::println("\n{:=<72}", "");
  std::println("Relevé de notes — {} ({})", etudiant.nomComplet(),
               etudiant.matricule());
  std::println("{:=<72}", "");

  std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}", "Code", "Intitulé", "Coef",
               "Crédits", "Note", "Statut");

  std::println("{:-<72}", "");

  for (const auto &[ue, note] : etudiant.resultats()) {
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}", ue.code(),
                 ue.intitule(), ue.coefficient(), ue.credits(), note,
                 note.estValidante() ? "Validée" : "Non validée");
  }

  std::println("{:-<72}", "");

  if (etudiant.aDesResultats()) {
    const auto &meilleur = etudiant.meilleurResultat();

    std::println("Moyenne : {:.2f}", uin::arrondir(etudiant.moyenne()));
    std::println("Crédits : {} / {}", etudiant.creditsObtenus(),
                 etudiant.creditsInscrits());
    std::println("Mention : {}", etudiant.mention());

    std::println("Meilleur résultat : {} ({:.2f})", meilleur.ue.code(),
                 meilleur.note);
  }

  std::println("{:-<72}", "");
  afficherSignataire("Visa du responsable :", responsable);
  afficherSignataire("Établi par :", agent);
}

// TP12 : Le classement affiche également le responsable pédagogique.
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

  for (const auto &[rang, etudiant] : classement) {
    std::println("{}. {} ({}) — Moyenne : {:.2f} — Mention : {}", rang,
                 etudiant->nomComplet(), etudiant->matricule(),
                 uin::arrondir(etudiant->moyenne()), etudiant->mention());
  }
}

[[nodiscard]] uin::UE saisirUE(int numero) {
  std::println("\nUE {}", numero);

  std::string code = uin::lireTexteNonVide(" Code : ");
  std::string intitule = uin::lireTexteNonVide(" Intitulé : ");

  const int credits = uin::lireEntier(" Crédits (1 à 30) : ", 1, 30);

  const int coefficient =
      uin::lireEntier(" Coefficient (1 à 10, 0 = égal aux crédits) : ", 0, 10);

  if (coefficient == 0) {
    return uin::UE{std::move(code), std::move(intitule), credits};
  }

  return uin::UE{std::move(code), std::move(intitule), credits,
                 static_cast<double>(coefficient)};
}

// Vérification du littéral personnalisé _note.
void testerLitteralNote() {
  using namespace uin::litteraux;

  assert(14.5_note < 16_note);

  std::println("\nTest du littéral _note :");
  std::println("14.5_note < 16_note : OK");
}

// TP11 : Manipulation des matrices.
void testerMatrices() {
  std::println("\n========== TP11 : MATRICES ==========");

  const Matrice notes{
      {12.0, 15.0, 9.0},
      {14.0, 11.0, 16.0},
      {8.0, 10.0, 12.0},
      {17.0, 13.5, 15.0},
  };

  const Matrice coefficients{
      {4.0},
      {3.0},
      {2.0},
  };

  constexpr double sommeCoefficients = 4.0 + 3.0 + 2.0;

  const Matrice moyennes = (notes * coefficients) * (1.0 / sommeCoefficients);

  std::println("Notes des étudiants :");
  std::cout << notes;

  std::println("\nCoefficients :");
  std::cout << coefficients;

  std::println("\nMoyennes pondérées :");
  std::cout << moyennes;
}

// TP10 : Planning des examens.
void testerPlanningExamens() {
  std::println("\n========== PLANNING DES EXAMENS ==========");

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

} // namespace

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
    std::println("UIN-Campus {} — Gestion d'une promotion\n", uin::version());

    const std::string nomPromotion =
        uin::lireTexteNonVide("Nom de la promotion : ");

    uin::Promotion promotion{nomPromotion};

    // TP12 : Création du responsable pédagogique.
    std::println("\n===== RESPONSABLE PÉDAGOGIQUE =====");

    uin::EtatCivil etatCivilResponsable = saisirEtatCivil();
    const uin::Grade grade = saisirGrade();

    const uin::Enseignant responsable{std::move(etatCivilResponsable), grade,
                                      uin::lireTexteNonVide(" Spécialité : ")};

    // TP12 : Création de l'agent de scolarité.
    std::println("\n===== AGENT DE SCOLARITÉ =====");

    const uin::Administratif agent{saisirEtatCivil(), "Scolarité",
                                   uin::lireTexteNonVide(" Fonction : ")};

    uin::Matricule::Generateur generateur{2026};

    const int nbUE = uin::lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);

    std::vector<uin::UE> unitesEnseignement;
    unitesEnseignement.reserve(static_cast<std::size_t>(nbUE));

    for (int i{1}; i <= nbUE; ++i) {
      unitesEnseignement.push_back(saisirUE(i));
    }

    const int nbEtudiants =
        uin::lireEntier("Nombre d'étudiants (1 à 200) : ", 1, 200);

    for (int i{1}; i <= nbEtudiants; ++i) {
      std::println("\n===== ÉTUDIANT {} / {} =====", i, nbEtudiants);

      uin::Matricule matricule = saisirMatricule(generateur);

      uin::Etudiant etudiant{{
          .matricule = std::move(matricule),
          .nom = uin::lireTexteNonVide("Nom : "),
          .prenom = uin::lireTexteNonVide("Prénom : "),
      }};

      for (const uin::UE &ue : unitesEnseignement) {
        std::println("\nUE : {} — {}", ue.code(), ue.intitule());

        const double valeurNote = uin::lireNote(" Note : ");

        etudiant.enregistrerResultat(ue, uin::Note{valeurNote});
      }

      try {
        promotion.inscrire(std::move(etudiant));
        std::println("Étudiant inscrit avec succès.");
      } catch (const std::invalid_argument &e) {
        std::println(stderr, "Inscription refusée : {}", e.what());
      } catch (const std::length_error &e) {
        std::println(stderr, "Inscription refusée : {}", e.what());
      }
    }

    std::println("\nNombre d'étudiants inscrits : {}", promotion.effectif());

    // TP12 : Transmission du responsable et de l'agent aux relevés.
    for (const uin::Etudiant &etudiant : promotion.etudiants()) {
      afficherReleve(etudiant, responsable, agent);
    }

    // TP12 : Transmission du responsable au classement.
    afficherClassement(promotion, responsable);

    testerPlanningExamens();
    testerMatrices();
    testerLitteralNote();

  } catch (const std::exception &e) {
    std::println(stderr, "Erreur : {}", e.what());
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
