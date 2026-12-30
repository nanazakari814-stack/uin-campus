#include "uincampus/departement.hpp"

#include "uincampus/enseignant.hpp"

#include <algorithm>
#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

Departement::Departement(std::string nom) : nom_{std::move(nom)} {
  if (nom_.empty()) {
    throw std::invalid_argument("Le nom du département ne peut pas être vide.");
  }
}

std::shared_ptr<Departement> Departement::creer(std::string nom) {
  return std::shared_ptr<Departement>(new Departement{std::move(nom)});
}

std::shared_ptr<const Enseignant>
Departement::recruter(std::shared_ptr<const Enseignant> enseignant) {
  if (!enseignant) {
    throw std::invalid_argument("Enseignant invalide.");
  }

  enseignants_.push_back(enseignant);
  return enseignant;
}

void Departement::seSeparerDe(std::string_view nomEnseignant) {
  std::erase_if(enseignants_, [nomEnseignant](const auto &enseignant) {
    return enseignant->nomComplet() == nomEnseignant;
  });
}

Filiere &
Departement::ouvrirFiliere(std::string nom,
                           std::shared_ptr<const Enseignant> responsable) {
  auto filiere =
      std::make_unique<Filiere>(std::move(nom), weak_from_this(), responsable);

  filieres_.push_back(std::move(filiere));

  return *filieres_.back();
}

std::string Departement::afficher() const {
  std::string resultat = std::format("Département : {}\n", nom_);

  for (const auto &filiere : filieres_) {
    resultat += std::format("  {}\n", filiere->description());
  }

  return resultat;
}

} // namespace uin
