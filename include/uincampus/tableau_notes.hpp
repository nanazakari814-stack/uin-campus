#ifndef UINCAMPUS_TABLEAU_NOTES_HPP
#define UINCAMPUS_TABLEAU_NOTES_HPP

#include <cstddef>
#include <utility>

class TableauNotes {
public:
  // Constructeur
  explicit TableauNotes(std::size_t taille);

  // Destructeur
  ~TableauNotes();

  // Constructeur de copie
  TableauNotes(const TableauNotes &autre);

  // Constructeur de déplacement
  TableauNotes(TableauNotes &&autre) noexcept;

  // Fonction swap
  friend void swap(TableauNotes &a, TableauNotes &b) noexcept {
    using std::swap;
    swap(a.donnees_, b.donnees_);
    swap(a.taille_, b.taille_);
  }

  // Opérateur d'affectation par copie-échange
  TableauNotes &operator=(TableauNotes autre) noexcept {
    swap(*this, autre);
    return *this;
  }

  // Retourner la taille
  std::size_t taille() const noexcept;

  // Accès aux notes
  double &operator[](std::size_t indice) noexcept;
  const double &operator[](std::size_t indice) const noexcept;

private:
  double *donnees_{nullptr};
  std::size_t taille_{0};
};

#endif
