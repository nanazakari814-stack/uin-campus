#include "uincampus/notes_csv.hpp"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <system_error>
#include <utility>
#include <vector>
namespace uin {

namespace {

const std::string BOM = "\xEF\xBB\xBF";
const std::string ENTETE = "matricule;nom;ue;note";

// Protège les champs contenant des caractères spéciaux.
std::string champCsv(const std::string &texte) {
  if (texte.find_first_of(";\"\r\n") == std::string::npos) {
    return texte;
  }

  std::string resultat = "\"";

  for (char caractere : texte) {
    if (caractere == '"') {
      resultat += "\"\"";
    } else {
      resultat += caractere;
    }
  }

  resultat += '"';
  return resultat;
}

// Convertit une note en utilisant la virgule décimale.
std::string reelCsv(double valeur) {
  std::ostringstream flux;
  flux.imbue(std::locale::classic());
  flux << std::setprecision(15) << valeur;

  std::string resultat = flux.str();

  for (char &caractere : resultat) {
    if (caractere == '.') {
      caractere = ',';
    }
  }

  return resultat;
}

// Découpe une ligne CSV en respectant les guillemets.
std::vector<std::string> decouperCsv(const std::string &ligne) {
  std::vector<std::string> champs;
  std::string champ;
  bool entreGuillemets = false;

  for (std::size_t i = 0; i < ligne.size(); ++i) {
    char c = ligne[i];

    if (c == '"') {
      if (entreGuillemets && i + 1 < ligne.size() && ligne[i + 1] == '"') {

        champ += '"';
        ++i;
      } else {
        entreGuillemets = !entreGuillemets;
      }
    } else if (c == ';' && !entreGuillemets) {
      champs.push_back(champ);
      champ.clear();
    } else {
      champ += c;
    }
  }

  if (entreGuillemets) {
    throw std::runtime_error("guillemet non fermé");
  }

  champs.push_back(champ);

  return champs;
}

// Analyse une ligne contenant une note.
NoteCsv analyserNote(const std::string &ligne) {
  std::vector<std::string> champs = decouperCsv(ligne);

  if (champs.size() != 4) {
    throw std::runtime_error("4 champs attendus, " +
                             std::to_string(champs.size()) + " trouvés");
  }

  std::string texteNote = champs[3];

  for (char &caractere : texteNote) {
    if (caractere == ',') {
      caractere = '.';
    }
  }

  std::istringstream flux(texteNote);
  flux.imbue(std::locale::classic());

  double note = 0.0;
  char reste = '\0';

  if (!(flux >> note) || (flux >> reste)) {
    throw std::runtime_error("note illisible");
  }

  if (note < 0.0 || note > 20.0) {
    throw std::runtime_error("note hors de l'intervalle [0,20]");
  }

  return {champs[0], champs[1], champs[2], note};
}

} // namespace

// Écriture du fichier CSV.
void ecrireCsv(const std::filesystem::path &chemin,
               const std::vector<NoteCsv> &notes) {
  std::filesystem::path temporaire = chemin;
  temporaire += ".tmp";

  {
    std::ofstream fichier(temporaire, std::ios::binary | std::ios::trunc);

    if (!fichier) {
      throw std::runtime_error("Impossible de créer le fichier temporaire");
    }

    fichier << BOM;
    fichier << ENTETE << '\n';

    for (const NoteCsv &note : notes) {
      fichier << champCsv(note.matricule) << ';' << champCsv(note.nom) << ';'
              << champCsv(note.codeUE) << ';' << reelCsv(note.note) << '\n';
    }

    fichier.close();

    if (!fichier) {
      throw std::runtime_error("Erreur pendant l'écriture du fichier CSV");
    }
  }

  std::error_code erreur;

  std::filesystem::rename(temporaire, chemin, erreur);

  if (erreur) {
    throw std::runtime_error("Impossible de remplacer le fichier : " +
                             erreur.message());
  }
}

// Lecture du fichier CSV.
ResultatLecture lireCsv(const std::filesystem::path &chemin) {
  std::ifstream fichier(chemin, std::ios::binary);

  if (!fichier) {
    throw std::runtime_error("Impossible d'ouvrir le fichier CSV");
  }

  ResultatLecture resultat;

  std::string ligne;
  std::size_t numeroLigne = 0;

  while (std::getline(fichier, ligne)) {
    ++numeroLigne;

    // Retire le caractère CR éventuel de Windows.
    if (!ligne.empty() && ligne.back() == '\r') {
      ligne.pop_back();
    }

    // Retire le BOM UTF-8 sur la première ligne.
    if (numeroLigne == 1 && ligne.compare(0, BOM.size(), BOM) == 0) {
      ligne.erase(0, BOM.size());
    }

    // Vérifie l'en-tête.
    if (numeroLigne == 1) {
      if (ligne != ENTETE) {
        throw std::runtime_error("En-tête CSV invalide");
      }

      continue;
    }

    // Ignore les lignes vides.
    if (ligne.empty()) {
      continue;
    }

    try {
      resultat.notes.push_back(analyserNote(ligne));
    } catch (const std::exception &erreur) {
      resultat.erreurs.push_back("ligne " + std::to_string(numeroLigne) +
                                 " : " + erreur.what());
    }
  }

  return resultat;
}

} // namespace uin
