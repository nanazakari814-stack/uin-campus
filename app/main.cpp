#include "uincampus/uincampus.hpp"

#include <cstdlib>
#include <exception>
#include <format>
#include <print>
#include <span>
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

void afficherReleve(const uin::Etudiant &etudiant) {
  std::println("\n{:=<72}", "");
  std::println("Relevé de notes — {} ({})", etudiant.nomComplet(),
               etudiant.matricule());
  std::println("{:=<72}", "");

  std::println("{:<8} {:<30} {:>5} {:>8} {:>6} {}", "Code", "Intitulé", "Coef",
               "Crédits", "Note", "Statut");

  std::println("{:-<72}", "");

  for (const auto &[ue, note] : etudiant.resultats()) {
    std::println("{:<8} {:<30} {:>5} {:>8} {:>6.2f} {}", ue.code(),
                 ue.intitule(), ue.coefficient(), ue.credits(), note.valeur(),
                 note.estValidante() ? "Validée" : "Non validée");
  }

  std::println("{:-<72}", "");

  if (etudiant.aDesResultats()) {
    std::println("Moyenne : {:.2f}\nCrédits : {} / {}\nMention : {}",
                 uin::arrondir(etudiant.moyenne()), etudiant.creditsObtenus(),
                 etudiant.creditsInscrits(), uin::libelle(etudiant.mention()));
  }
}

void afficherClassement(const uin::Promotion &promotion) {
  std::println("\n{:=<72}", "");
  std::println("CLASSEMENT — {}", promotion.nom());
  std::println("{:=<72}", "");

  const auto classement = promotion.classement();

  if (classement.empty()) {
    std::println("Aucun étudiant avec des résultats.");
    return;
  }

  int rang{1};

  for (const uin::Etudiant *etudiant : classement) {
    std::println("{}. {} ({}) — Moyenne : {:.2f} — Mention : {}", rang++,
                 etudiant->nomComplet(), etudiant->matricule(),
                 uin::arrondir(etudiant->moyenne()),
                 uin::libelle(etudiant->mention()));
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

      uin::Etudiant etudiant{{
          .matricule = uin::lireTexteNonVide("Matricule : "),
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
      }
    }

    std::println("\nNombre d'étudiants inscrits : {}", promotion.effectif());

    for (const uin::Etudiant &etudiant : promotion.etudiants()) {
      afficherReleve(etudiant);
    }

    afficherClassement(promotion);

  } catch (const std::exception &e) {
    std::println(stderr, "Erreur : {}", e.what());
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
