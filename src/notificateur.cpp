#include "uincampus/notificateur.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

// ============================================================
// Classe Notificateur
// ============================================================

void Notificateur::envoyer(std::string_view destinataire,
                           std::string_view message) {
  if (message.empty()) {
    throw std::invalid_argument("Le message ne peut pas être vide.");
  }

  if (!destinataireValide(destinataire)) {
    throw std::invalid_argument("Le destinataire est invalide.");
  }

  transmettre(destinataire, message);

  ++nombreEnvois_;
}

std::size_t Notificateur::nombreEnvois() const noexcept {
  return nombreEnvois_;
}

// ============================================================
// Classe NotificateurSMS
// ============================================================

bool NotificateurSMS::destinataireValide(std::string_view numero) const {
  constexpr std::string_view indicatif = "+227";

  if (numero.size() != indicatif.size() + 8) {
    return false;
  }

  if (!numero.starts_with(indicatif)) {
    return false;
  }

  return std::ranges::all_of(
      numero.substr(indicatif.size()),
      [](char caractere) { return caractere >= '0' && caractere <= '9'; });
}

void NotificateurSMS::transmettre(std::string_view numero,
                                  std::string_view message) {
  std::cout << "[SMS -> " << numero << "] " << message.substr(0, 160) << '\n';
}

// ============================================================
// Classe NotificateurCourriel
// ============================================================

bool NotificateurCourriel::destinataireValide(std::string_view adresse) const {
  const std::size_t positionArobase = adresse.find('@');

  if (positionArobase == std::string_view::npos || positionArobase == 0) {
    return false;
  }

  const std::size_t positionPoint = adresse.find('.', positionArobase + 1);

  return positionPoint != std::string_view::npos &&
         positionPoint < adresse.size() - 1;
}

void NotificateurCourriel::transmettre(std::string_view adresse,
                                       std::string_view message) {
  dernierDestinataire_ = adresse;

  std::cout << "[Courriel -> " << adresse << "] " << message << '\n';
}

bool NotificateurCourriel::accuseRecu(std::string_view adresse) const {
  return adresse == dernierDestinataire_;
}
