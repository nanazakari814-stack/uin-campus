#pragma once

#include "uincampus/filiere.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

class Enseignant;

class Departement : public std::enable_shared_from_this<Departement> {

public:
  [[nodiscard]] static std::shared_ptr<Departement> creer(std::string nom);

  [[nodiscard]] std::string_view nom() const { return nom_; }

  [[nodiscard]] std::shared_ptr<const Enseignant>
  recruter(std::shared_ptr<const Enseignant> enseignant);

  void seSeparerDe(std::string_view nomEnseignant);

  Filiere &
  ouvrirFiliere(std::string nom,
                std::shared_ptr<const Enseignant> responsable = nullptr);

  [[nodiscard]] std::string afficher() const;

private:
  explicit Departement(std::string nom);

  std::string nom_;

  std::vector<std::shared_ptr<const Enseignant>> enseignants_;

  std::vector<std::unique_ptr<Filiere>> filieres_;
};

} // namespace uin
