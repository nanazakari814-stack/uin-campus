#ifndef UINCAMPUS_AVEC_ACCUSE_RECEPTION_HPP
#define UINCAMPUS_AVEC_ACCUSE_RECEPTION_HPP

#include <string_view>

class AvecAccuseReception {
public:
  virtual ~AvecAccuseReception() = default;

  [[nodiscard]] virtual bool
  accuseRecu(std::string_view destinataire) const = 0;
};

#endif
