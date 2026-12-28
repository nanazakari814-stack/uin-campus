#pragma once

#include "uincampus/regles.hpp"

namespace uin {

/// Note sur 20.
/// Invariant : noteMin <= valeur() <= noteMax.
class Note {
public:
  explicit Note(double valeur);

  [[nodiscard]] double valeur() const { return valeur_; }

  [[nodiscard]] bool estValidante() const { return valeur_ >= seuilValidation; }

private:
  double valeur_;
};

} // namespace uin
