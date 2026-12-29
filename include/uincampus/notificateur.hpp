#ifndef UINCAMPUS_NOTIFICATEUR_HPP
#define UINCAMPUS_NOTIFICATEUR_HPP

#include <cstddef>
#include <string>
#include <string_view>

#include "uincampus/avec_accuse_reception.hpp"

class Notificateur {
public:
  virtual ~Notificateur() = default;

  void envoyer(std::string_view destinataire, std::string_view message);

  [[nodiscard]] std::size_t nombreEnvois() const noexcept;

  [[nodiscard]] virtual std::string_view canal() const noexcept = 0;

private:
  [[nodiscard]] virtual bool
  destinataireValide(std::string_view destinataire) const = 0;

  virtual void transmettre(std::string_view destinataire,
                           std::string_view message) = 0;

  std::size_t nombreEnvois_{0};
};

class NotificateurSMS final : public Notificateur {
public:
  [[nodiscard]] std::string_view canal() const noexcept override {
    return "SMS";
  }

private:
  static constexpr std::size_t longueurMax = 160;

  [[nodiscard]] bool destinataireValide(std::string_view numero) const override;

  void transmettre(std::string_view numero, std::string_view message) override;
};

class NotificateurCourriel final : public Notificateur,
                                   public AvecAccuseReception {
public:
  [[nodiscard]] std::string_view canal() const noexcept override {
    return "Courriel";
  }

  [[nodiscard]] bool accuseRecu(std::string_view adresse) const override;

private:
  [[nodiscard]] bool
  destinataireValide(std::string_view adresse) const override;

  void transmettre(std::string_view adresse, std::string_view message) override;

  std::string dernierDestinataire_;
};

#endif
