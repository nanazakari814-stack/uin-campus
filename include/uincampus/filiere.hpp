#pragma once

#include <memory>
#include <string>
#include <string_view>

namespace uin {

class Departement;
class Enseignant;

class Filiere {
public:
  Filiere(std::string nom, std::weak_ptr<const Departement> departement,
          std::weak_ptr<const Enseignant> responsable);

  [[nodiscard]] std::string_view nom() const { return nom_; }

  [[nodiscard]] std::string description() const;

  void definirResponsable(std::weak_ptr<const Enseignant> responsable);

private:
  std::string nom_;
  std::weak_ptr<const Departement> departement_;
  std::weak_ptr<const Enseignant> responsable_;
};

} // namespace uin
