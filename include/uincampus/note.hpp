#pragma once

#include "uincampus/regles.hpp"

#include <compare>
#include <format>
#include <iosfwd>

namespace uin {

/// Note sur 20.
/// Invariant : noteMin <= valeur() <= noteMax.
class Note {
public:
  explicit Note(double valeur);

  [[nodiscard]] static Note depuisBareme(double valeur, double bareme);

  [[nodiscard]] double valeur() const { return valeur_; }

  [[nodiscard]] bool estValidante() const { return valeur_ >= seuilValidation; }

  [[nodiscard]] Mention mention() const { return mentionPour(valeur_); }

  // Comparaisons automatiques entre deux notes.
  friend auto operator<=>(const Note &, const Note &) = default;

  // Affichage avec std::cout.
  friend std::ostream &operator<<(std::ostream &flux, const Note &note);

private:
  double valeur_;
};

namespace litteraux {

[[nodiscard]] Note operator""_note(long double valeur);
[[nodiscard]] Note operator""_note(unsigned long long valeur);

} // namespace litteraux

} // namespace uin

// Permet d'utiliser std::format et std::println avec une Note.
template <> struct std::formatter<uin::Note> : std::formatter<double> {
  auto format(const uin::Note &note, std::format_context &ctx) const {
    return std::formatter<double>::format(note.valeur(), ctx);
  }
};
