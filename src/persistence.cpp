#include "uincampus/persistence.hpp"
#include "uincampus/erreurs.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <format>
#include <fstream>
#include <string>
#include <string_view>
#include <system_error>

namespace uin {

namespace {

using json = nlohmann::json;
namespace fs = std::filesystem;

constexpr std::string_view identifiantFormat = "uin-campus";

// Écriture sécurisée dans un fichier temporaire
void ecrireFichier(const fs::path &chemin, std::string_view contenu) {
  auto temporaire = chemin;
  temporaire += ".tmp";

  {
    std::ofstream fichier(temporaire, std::ios::binary);

    if (!fichier) {
      throw ErreurFichier("Impossible de créer le fichier temporaire.");
    }

    fichier.write(contenu.data(), static_cast<std::streamsize>(contenu.size()));

    if (!fichier) {
      fichier.close();
      fs::remove(temporaire);
      throw ErreurFichier("Erreur pendant l'écriture du fichier.");
    }
  }

  std::error_code erreur;
  fs::rename(temporaire, chemin, erreur);

  if (erreur) {
    fs::remove(temporaire);
    throw ErreurFichier(std::format("Impossible de remplacer le fichier : {}",
                                    erreur.message()));
  }
}

// Horodatage UTC
std::string horodatage() {
  const auto maintenant = std::chrono::floor<std::chrono::seconds>(
      std::chrono::system_clock::now());

  return std::format("{:%Y-%m-%dT%H:%M:%SZ}", maintenant);
}

// Conversion du type d'évaluation en texte
std::string versTexte(TypeEvaluation type) {
  switch (type) {
  case TypeEvaluation::ExamenSeul:
    return "examen-seul";

  case TypeEvaluation::ControleContinuEtExamen:
    return "controle-continu-examen";

  case TypeEvaluation::MoyenneDesDevoirs:
    return "moyenne-devoirs";
  }

  throw FormatInvalide("Type d'évaluation inconnu.");
}

// Conversion du texte en type d'évaluation
TypeEvaluation typeDepuisTexte(std::string_view texte) {
  if (texte == "examen-seul")
    return TypeEvaluation::ExamenSeul;

  if (texte == "controle-continu-examen")
    return TypeEvaluation::ControleContinuEtExamen;

  if (texte == "moyenne-devoirs")
    return TypeEvaluation::MoyenneDesDevoirs;

  throw FormatInvalide("Type d'évaluation invalide.");
}

// Conversion d'une UE en JSON
json versJson(const UE &ue) {
  const auto p = ue.evaluation().parametres();

  json evaluation = {{"type", versTexte(p.type)}};

  if (p.type == TypeEvaluation::ControleContinuEtExamen) {
    evaluation["poidsControleContinu"] = p.poidsControleContinu;
  }

  if (p.type == TypeEvaluation::MoyenneDesDevoirs) {
    evaluation["nombreDevoirs"] = p.nombreDevoirs;
  }

  return {{"code", ue.code()},
          {"intitule", ue.intitule()},
          {"credits", ue.credits()},
          {"coefficient", ue.coefficient()},
          {"evaluation", evaluation}};
}

// Conversion d'un étudiant en JSON
json versJson(const Etudiant &etudiant) {
  json resultats = json::array();

  for (const auto &resultat : etudiant.resultats()) {
    resultats.push_back(
        {{"ue", resultat.ue->code()}, {"note", resultat.note.valeur()}});
  }

  return {{"matricule", etudiant.matricule().texte()},
          {"nom", etudiant.nom()},
          {"prenom", etudiant.prenom()},
          {"resultats", resultats}};
}

// Conversion d'un enseignant en JSON
json versJson(const Enseignant &enseignant) {
  return {{"nom", enseignant.nom()},
          {"prenom", enseignant.prenom()},
          {"grade", static_cast<int>(enseignant.grade())},
          {"specialite", enseignant.specialite()}};
}

// Conversion d'un agent administratif en JSON
json versJson(const Administratif &agent) {
  return {{"nom", agent.nom()},
          {"prenom", agent.prenom()},
          {"service", agent.service()},
          {"fonction", agent.fonction()}};
}

// Conversion de toutes les données en JSON
json versJson(const DonneesUIN &donnees) {
  json ues = json::array();

  for (const auto &ue : donnees.semestre.ues()) {
    ues.push_back(versJson(*ue));
  }

  json etudiants = json::array();

  for (const auto &etudiant : donnees.promotion.etudiants()) {
    etudiants.push_back(versJson(etudiant));
  }

  return {{"format", identifiantFormat},
          {"version", versionFormat},
          {"exporteLe", horodatage()},

          {"semestre", {{"libelle", donnees.semestre.libelle()}, {"ues", ues}}},

          {"promotion",
           {{"nom", donnees.promotion.nom()}, {"etudiants", etudiants}}},

          {"responsable", versJson(donnees.responsable)},
          {"agent", versJson(donnees.agent)},

          {"generateurMatricules",
           {{"annee", donnees.generateur.annee()},
            {"dernierNumero", donnees.generateur.dernierNumero()}}}};
}

// Reconstruction d'une UE
UE ueDepuisJson(const json &j) {
  const auto &evaluation = j.at("evaluation");

  ParametresEvaluation p;
  p.type = typeDepuisTexte(evaluation.at("type").get<std::string>());

  if (p.type == TypeEvaluation::ControleContinuEtExamen) {
    p.poidsControleContinu =
        evaluation.at("poidsControleContinu").get<double>();
  }

  if (p.type == TypeEvaluation::MoyenneDesDevoirs) {
    p.nombreDevoirs = evaluation.at("nombreDevoirs").get<int>();
  }

  auto mode = creerModeEvaluation(p);

  return UE(j.at("code").get<std::string>(),
            j.at("intitule").get<std::string>(), j.at("credits").get<int>(),
            j.at("coefficient").get<double>(),
            std::shared_ptr<const ModeEvaluation>(std::move(mode)));
}

// Reconstruction d'un étudiant
Etudiant etudiantDepuisJson(const json &j, const Semestre &semestre) {
  Identite identite{Matricule(j.at("matricule").get<std::string>()),
                    j.at("nom").get<std::string>(),
                    j.at("prenom").get<std::string>()};

  Etudiant etudiant(std::move(identite));

  for (const auto &resultat : j.at("resultats")) {
    const auto code = resultat.at("ue").get<std::string>();
    auto ue = semestre.chercher(code);

    if (!ue) {
      throw FormatInvalide(
          std::format("UE inconnue dans les résultats : {}", code));
    }

    etudiant.enregistrerResultat(std::move(ue),
                                 Note(resultat.at("note").get<double>()));
  }

  return etudiant;
}

// Reconstruction d'un enseignant
Enseignant enseignantDepuisJson(const json &j) {
  const int valeurGrade = j.at("grade").get<int>();

  if (valeurGrade < 0 || valeurGrade > static_cast<int>(Grade::Professeur)) {
    throw FormatInvalide("Grade de l'enseignant invalide.");
  }

  return Enseignant(EtatCivil{j.at("nom").get<std::string>(),
                              j.at("prenom").get<std::string>()},
                    static_cast<Grade>(valeurGrade),
                    j.at("specialite").get<std::string>());
}

// Reconstruction d'un agent administratif
Administratif administratifDepuisJson(const json &j) {
  return Administratif(EtatCivil{j.at("nom").get<std::string>(),
                                 j.at("prenom").get<std::string>()},
                       j.at("service").get<std::string>(),
                       j.at("fonction").get<std::string>());
}

// Reconstruction des données complètes
DonneesUIN donneesDepuisJson(const json &j) {
  if (j.at("format") != identifiantFormat) {
    throw FormatInvalide("Format de fichier invalide.");
  }

  if (j.at("version") != versionFormat) {
    throw FormatInvalide("Version de fichier incompatible.");
  }

  Semestre semestre(j.at("semestre").at("libelle").get<std::string>());

  for (const auto &element : j.at("semestre").at("ues")) {
    semestre.ajouterUE(ueDepuisJson(element));
  }

  Promotion promotion(j.at("promotion").at("nom").get<std::string>());

  for (const auto &element : j.at("promotion").at("etudiants")) {
    promotion.inscrire(etudiantDepuisJson(element, semestre));
  }

  const auto &generateurJson = j.at("generateurMatricules");

  Matricule::Generateur generateur(
      generateurJson.at("annee").get<int>(),
      generateurJson.at("dernierNumero").get<int>());

  for (const auto &etudiant : promotion.etudiants()) {
    if (etudiant.matricule().annee() == generateur.annee() &&
        etudiant.matricule().numero() > generateur.dernierNumero()) {
      throw FormatInvalide("Le générateur de matricules est en retard.");
    }
  }

  return DonneesUIN{std::move(semestre), std::move(promotion),
                    enseignantDepuisJson(j.at("responsable")),
                    administratifDepuisJson(j.at("agent")),
                    std::move(generateur)};
}

// Protection des champs CSV
std::string champCsv(std::string_view valeur) {
  if (valeur.find_first_of(";\"\r\n") == std::string_view::npos) {
    return std::string(valeur);
  }

  std::string resultat = "\"";

  for (char c : valeur) {
    if (c == '"') {
      resultat += "\"\"";
    } else {
      resultat += c;
    }
  }

  resultat += '"';
  return resultat;
}

// Formatage d'une note pour CSV
std::string reelCsv(double valeur) {
  auto resultat = std::format("{:.2f}", valeur);

  std::replace(resultat.begin(), resultat.end(), '.', ',');

  return resultat;
}

} // namespace

// Sauvegarde JSON
void sauvegarder(const DonneesUIN &donnees,
                 const std::filesystem::path &chemin) {
  const std::string contenu = versJson(donnees).dump(2) + "\n";

  ecrireFichier(chemin, contenu);
}

// Chargement JSON
DonneesUIN charger(const std::filesystem::path &chemin) {
  try {
    std::ifstream fichier(chemin, std::ios::binary);

    if (!fichier) {
      throw ErreurFichier("Impossible d'ouvrir le fichier JSON.");
    }

    json donnees;
    fichier >> donnees;

    return donneesDepuisJson(donnees);

  } catch (const nlohmann::json::exception &e) {
    throw FormatInvalide(std::format("Fichier JSON invalide : {}", e.what()));
  } catch (const std::invalid_argument &e) {
    throw FormatInvalide(std::format("Données invalides : {}", e.what()));
  } catch (const ConflitDonnees &e) {
    throw FormatInvalide(
        std::format("Conflit dans les données : {}", e.what()));
  }
}

// Exportation CSV
void exporterNotesCsv(const Promotion &promotion,
                      const std::filesystem::path &chemin) {
  std::string contenu = "\xEF\xBB\xBF";

  contenu += "matricule;nom;prenom;ue;note\n";

  for (const auto &etudiant : promotion.etudiants()) {
    for (const auto &resultat : etudiant.resultats()) {
      contenu += champCsv(etudiant.matricule().texte());
      contenu += ';';
      contenu += champCsv(etudiant.nom());
      contenu += ';';
      contenu += champCsv(etudiant.prenom());
      contenu += ';';
      contenu += champCsv(resultat.ue->code());
      contenu += ';';
      contenu += reelCsv(resultat.note.valeur());
      contenu += '\n';
    }
  }

  ecrireFichier(chemin, contenu);
}

} // namespace uin
