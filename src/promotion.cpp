#include "uincampus/promotion.hpp"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace uin {

static_assert(std::is_nothrow_move_constructible_v<Note>);
static_assert(std::is_nothrow_move_constructible_v<UE>);
static_assert(std::is_nothrow_move_constructible_v<Etudiant>);
static_assert(std::is_nothrow_move_assignable_v<Etudiant>);

Promotion::Promotion(std::string nom) : nom_{std::move(nom)} {
  if (nom_.empty()) {
    throw std::invalid_argument("Promotion : le nom est obligatoire");
  }
}

void Promotion::inscrire(Etudiant etudiant) {
  if (estInscrit(etudiant.matricule())) {
    throw std::invalid_argument(
        std::format("Le matricule {} est déjà inscrit", etudiant.matricule()));
  }

  etudiants_.push_back(std::move(etudiant));
}

bool Promotion::estInscrit(std::string_view matricule) const {
  return chercher(matricule) != nullptr;
}

const Etudiant *Promotion::chercher(std::string_view matricule) const {
  const auto it = std::find_if(etudiants_.begin(), etudiants_.end(),
                               [matricule](const Etudiant &etudiant) {
                                 return etudiant.matricule() == matricule;
                               });

  return it != etudiants_.end() ? &(*it) : nullptr;
}

Etudiant Promotion::retirer(std::string_view matricule) {
  const auto it = std::find_if(etudiants_.begin(), etudiants_.end(),
                               [matricule](const Etudiant &etudiant) {
                                 return etudiant.matricule() == matricule;
                               });

  if (it == etudiants_.end()) {
    throw std::out_of_range(
        std::format("Aucun étudiant avec le matricule {}", matricule));
  }

  Etudiant etudiant{std::move(*it)};
  etudiants_.erase(it);

  return etudiant;
}

std::vector<const Etudiant *> Promotion::classement() const {
  std::vector<const Etudiant *> resultat;

  for (const Etudiant &etudiant : etudiants_) {
    if (etudiant.aDesResultats()) {
      resultat.push_back(&etudiant);
    }
  }

  std::stable_sort(resultat.begin(), resultat.end(),
                   [](const Etudiant *a, const Etudiant *b) {
                     return a->moyenne() > b->moyenne();
                   });

  return resultat;
}

} // namespace uin
