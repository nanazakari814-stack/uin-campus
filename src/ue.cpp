#include "uincampus/ue.hpp"

#include <memory>
#include <stdexcept>
#include <utility>

namespace {

const std::shared_ptr<const uin::ModeEvaluation> &examenSeulParDefaut() {
  static const std::shared_ptr<const uin::ModeEvaluation> mode =
      std::make_shared<const uin::ExamenSeul>();

  return mode;
}

} // namespace

namespace uin {

UE::UE(std::string code, std::string intitule, int credits, double coefficient,
       std::shared_ptr<const ModeEvaluation> evaluation)
    : code_{std::move(code)}, intitule_{std::move(intitule)}, credits_{credits},
      coefficient_{coefficient},
      evaluation_{evaluation ? std::move(evaluation) : examenSeulParDefaut()} {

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
