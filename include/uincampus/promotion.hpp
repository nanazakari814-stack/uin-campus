#pragma once

#include "uincampus/etudiant.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

/// Ensemble des étudiants d'une promotion.
/// Invariants : nom non vide ; matricules uniques.
class Promotion {
public:
  static constexpr std::size_t effectifMax = 200;

  struct LigneClassement {
    int rang;
    const Etudiant *etudiant;
  };

  /// Construit une promotion.
  /// @throws std::invalid_argument si le nom est vide.
  explicit Promotion(std::string nom);

  [[nodiscard]] const std::string &nom() const { return nom_; }

  [[nodiscard]] std::size_t effectif() const { return etudiants_.size(); }

  [[nodiscard]] const std::vector<Etudiant> &etudiants() const {
    return etudiants_;
  }

  /// Inscrit un étudiant.
  /// @throws ConflitDonnees si le matricule existe déjà.
  /// @throws CapaciteAtteinte si la promotion est pleine.
  void inscrire(Etudiant etudiant);

  [[nodiscard]] bool estInscrit(std::string_view matricule) const;

  [[nodiscard]] const Etudiant *chercher(std::string_view matricule) const;

  /// Retire un étudiant.
  /// @throws std::out_of_range si l'étudiant est introuvable.
  [[nodiscard]] Etudiant retirer(std::string_view matricule);

  [[nodiscard]] std::vector<LigneClassement> classement() const;

private:
  std::string nom_;
  std::vector<Etudiant> etudiants_;
};

} // namespace uin
