#include "uincampus/import_notes.hpp"

#include <format>
#include <optional>
#include <sstream>
#include <utility>

namespace uin {

namespace {

std::optional<double> versReel(std::string_view texte) {
  std::string copie{texte};

  for (char &c : copie) {
    if (c == ',') {
      c = '.';
    }
  }

  std::istringstream flux{copie};
  double valeur{};
  char reste{};

  if (!(flux >> valeur) || (flux >> reste)) {
    return std::nullopt;
  }

  return valeur;
}

} // namespace

std::expected<SaisieNote, std::string> analyserLigne(std::string_view ligne) {
  const auto p1 = ligne.find(';');

  const auto p2 = (p1 == std::string_view::npos) ? p1 : ligne.find(';', p1 + 1);

  if (p2 == std::string_view::npos ||
      ligne.find(';', p2 + 1) != std::string_view::npos) {
    return std::unexpected("format attendu : matricule;codeUE;note");
  }

  SaisieNote saisie{std::string{ligne.substr(0, p1)},
                    std::string{ligne.substr(p1 + 1, p2 - p1 - 1)}, 0.0};

  if (saisie.matricule.empty() || saisie.codeUE.empty()) {
    return std::unexpected("matricule ou code d'UE manquant");
  }

  const std::string_view texteNote = ligne.substr(p2 + 1);
  const auto note = versReel(texteNote);

  if (!note) {
    return std::unexpected(std::format("note illisible : « {} »", texteNote));
  }

  if (*note < 0.0 || *note > 20.0) {
    return std::unexpected(std::format("note hors barème : {}", *note));
  }

  saisie.note = *note;

  return saisie;
}

// ============================================================
// EXCEPTION IMPORTINVALIDE
// ============================================================

ImportInvalide::ImportInvalide(std::vector<std::string> erreurs)
    : std::runtime_error{std::format("Import refusé : {} ligne(s) invalide(s)",
                                     erreurs.size())},
      erreurs_{std::make_shared<const std::vector<std::string>>(
          std::move(erreurs))} {}

const std::vector<std::string> &ImportInvalide::erreurs() const noexcept {
  return *erreurs_;
}

// ============================================================
// CLASSE CARNET
// ============================================================

void Carnet::importer(std::span<const std::string> lignes) {
  // 1. Analyser toutes les lignes sans modifier le carnet.

  std::vector<SaisieNote> nouvelles;
  std::vector<std::string> erreurs;

  for (std::size_t i = 0; i < lignes.size(); ++i) {
    if (auto saisie = analyserLigne(lignes[i])) {
      nouvelles.push_back(std::move(*saisie));
    } else {
      erreurs.push_back(std::format("ligne {} : {}", i + 1, saisie.error()));
    }
  }

  // 2. Si une ligne est invalide, annuler tout l'import.

  if (!erreurs.empty()) {
    throw ImportInvalide{std::move(erreurs)};
  }

  // 3. Préparer le nouvel état sur une copie.

  std::vector<SaisieNote> resultat = saisies_;

  resultat.reserve(resultat.size() + nouvelles.size());

  for (SaisieNote &saisie : nouvelles) {
    resultat.push_back(std::move(saisie));
  }

  // 4. Valider l'import avec swap.

  saisies_.swap(resultat);
}

std::size_t Carnet::taille() const noexcept { return saisies_.size(); }

} // namespace uin
