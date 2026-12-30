#include "uincampus/promotion.hpp"

#include "uincampus/calculs.hpp"
#include "uincampus/erreurs.hpp"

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
  if (etudiants_.size() >= effectifMax) {
    throw CapaciteAtteinte(
        std::format("La promotion {} a atteint son effectif maximal de {}",
                    nom_, effectifMax));
  }

  if (estInscrit(etudiant.matricule().texte())) {
    throw ConflitDonnees(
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

std::vector<Promotion::LigneClassement> Promotion::classement() const {
  std::vector<const Etudiant *> tries;
  tries.reserve(etudiants_.size());

  for (const Etudiant &etudiant : etudiants_) {
    if (etudiant.aDesResultats()) {
      tries.push_back(&etudiant);
    }
  }

  std::stable_sort(tries.begin(), tries.end(),
                   [](const Etudiant *a, const Etudiant *b) {
                     return a->moyenne() > b->moyenne();
                   });

  std::vector<LigneClassement> lignes;
  lignes.reserve(tries.size());

  for (std::size_t i{0}; i < tries.size(); ++i) {
    const bool exAequo = i > 0 && arrondir(tries[i]->moyenne()) ==
                                      arrondir(tries[i - 1]->moyenne());

    const int rang = exAequo ? lignes.back().rang : static_cast<int>(i) + 1;

    lignes.push_back(LigneClassement{.rang = rang, .etudiant = tries[i]});
  }

  return lignes;
}

} // namespace uin
