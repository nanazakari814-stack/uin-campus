#include "uincampus/note.hpp"

#include <stdexcept>

namespace uin {

Note::Note(double valeur) : valeur_{valeur} {
  if (!estNoteValide(valeur_)) {
    throw std::invalid_argument(
        "Note : la valeur doit être comprise entre 0 et 20");
  }
}

} // namespace uin
