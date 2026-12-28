#include "uincampus/ue.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

UE::UE(std::string code, std::string intitule, int credits, double coefficient)
    : code_{std::move(code)}, intitule_{std::move(intitule)}, credits_{credits},
      coefficient_{coefficient} {
  if (code_.empty()) {
    throw std::invalid_argument("UE : le code ne peut pas être vide");
  }

  if (intitule_.empty()) {
    throw std::invalid_argument("UE : l'intitule ne peut pas être vide");
  }

  if (credits_ <= 0) {
    throw std::invalid_argument("UE : les credits doivent etre positifs");
  }

  if (coefficient_ <= 0.0) {
    throw std::invalid_argument("UE : le coefficient doit etre positif");
  }
}

UE::UE(std::string code, std::string intitule, int credits)
    : UE{std::move(code), std::move(intitule), credits,
         static_cast<double>(credits)} {}

} // namespace uin
