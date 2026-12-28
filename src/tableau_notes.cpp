#include "uincampus/tableau_notes.hpp"

#include <algorithm>
#include <utility>

// Constructeur
TableauNotes::TableauNotes(std::size_t taille)
    : donnees_{taille > 0 ? new double[taille]{} : nullptr}, taille_{taille} {}

// Destructeur
TableauNotes::~TableauNotes() { delete[] donnees_; }

// Constructeur de copie
TableauNotes::TableauNotes(const TableauNotes &autre)
    : donnees_{autre.taille_ > 0 ? new double[autre.taille_] : nullptr},
      taille_{autre.taille_} {
  if (taille_ > 0) {
    std::copy_n(autre.donnees_, taille_, donnees_);
  }
}

// Constructeur de déplacement
TableauNotes::TableauNotes(TableauNotes &&autre) noexcept
    : donnees_{std::exchange(autre.donnees_, nullptr)},
      taille_{std::exchange(autre.taille_, 0)} {}

// Retourner la taille du tableau
std::size_t TableauNotes::taille() const noexcept { return taille_; }

// Accès à une note modifiable
double &TableauNotes::operator[](std::size_t indice) noexcept {
  return donnees_[indice];
}

// Accès à une note en lecture seule
const double &TableauNotes::operator[](std::size_t indice) const noexcept {
  return donnees_[indice];
}
