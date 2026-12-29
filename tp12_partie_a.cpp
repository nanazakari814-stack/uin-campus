#include <iostream>
#include <string>

class Personne {
public:
    explicit Personne(std::string nom) : nom_{std::move(nom)} {
        std::cout << "Personne(" << nom_ << ")\n";
    }

    [[nodiscard]] const std::string& nom() const {
        return nom_;
    }

private:
    std::string nom_;
};

class Etudiant : public virtual Personne {
public:
    Etudiant(std::string nom, std::string matricule)
        : Personne{nom}, matricule_{std::move(matricule)} {
        std::cout << "Etudiant(" << matricule_ << ")\n";
    }

private:
    std::string matricule_;
};

class Employe : public virtual Personne {
public:
    Employe(std::string nom, long long indemnite)
        : Personne{nom}, indemnite_{indemnite} {
        std::cout << "Employe(" << indemnite_ << ")\n";
    }

private:
    long long indemnite_;
};

class Moniteur : public Etudiant, public Employe {
public:
      Moniteur(std::string nom, std::string matricule,
         long long indemnite, std::string ue)
    : Personne{nom},
      Etudiant{nom, matricule},
      Employe{nom, indemnite},
      ue_{std::move(ue)} {    
}

private:
    std::string ue_;
};

int main() {
    Moniteur m{"Garba", "UIN-2026-042", 45'000, "INF201"};

    std::cout << "Taille de Moniteur : " << sizeof(Moniteur)
              << " octets\n";

    // À décommenter pour la question A.2 :
     std::cout << m.nom() << '\n';

    return 0;
}
