#include "uincampus/filiere.hpp"

#include "uincampus/enseignant.hpp"

#include <format>
#include <utility>

namespace uin {

Filiere::Filiere(std::string nom, std::weak_ptr<const Departement> departement,
                 std::weak_ptr<const Enseignant> responsable)
    : nom_{std::move(nom)}, departement_{std::move(departement)},
      responsable_{std::move(responsable)} {}

std::string Filiere::description() const {
  const auto responsable = responsable_.lock();

  if (!responsable) {
    return std::format("{} : poste vacant", nom_);
  }

  return std::format("{} : responsable {}", nom_, responsable->nomComplet());
}

void Filiere::definirResponsable(std::weak_ptr<const Enseignant> responsable) {
  responsable_ = std::move(responsable);
}

} // namespace uin
