#include <iostream>
#include <optional>
#include <string>
#include <utility>

class Personne {
public:
    explicit Personne(std::string nom)
        : nom_{std::move(nom)} {
    }

    [[nodiscard]] const std::string& nom() const {
        return nom_;
    }

private:
    std::string nom_;
};

struct ContratMonitorat {
    long long indemnite;
    std::string ueEncadree;
};

class Etudiant : public Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{std::move(nom)},
          matricule_{std::move(matricule)} {
    }

    void signerContrat(ContratMonitorat contrat) {
        monitorat_ = std::move(contrat);
    }

    void terminerContrat() {
        monitorat_.reset();
    }

    [[nodiscard]] bool estMoniteur() const {
        return monitorat_.has_value();
    }

    [[nodiscard]] const std::optional<ContratMonitorat>& monitorat() const {
        return monitorat_;
    }

private:
    std::string matricule_;
    std::optional<ContratMonitorat> monitorat_;
};

int main() {
    Etudiant e{"Garba", "UIN-2026-042"};

    std::cout << "Etudiant : " << e.nom() << '\n';

    e.signerContrat({
        .indemnite = 45'000,
        .ueEncadree = "INF201"
    });

    if (e.estMoniteur()) {
        std::cout << e.nom()
                  << " encadre " << e.monitorat()->ueEncadree
                  << " pour " << e.monitorat()->indemnite
                  << " F\n";
    }

    e.terminerContrat();

    if (!e.estMoniteur()) {
        std::cout << "Le contrat de monitorat est termine.\n";
    }

    return 0;
}

