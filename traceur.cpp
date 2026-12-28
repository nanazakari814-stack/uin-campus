#include <print>
#include <string>
#include <utility>

struct Trace {
    explicit Trace(std::string nom)
        : nom_{std::move(nom)}
    {
        std::println("+{}", nom_);
    }

    ~Trace() {
        std::println("-{}", nom_);
    }

    std::string nom_;
};

class Salle {
public:
    Salle()
        : tableau_{"tableau"}, projecteur_{"projecteur"}
    {
        std::println("Salle prête");
    }

    ~Salle() {
        std::println("Salle fermée");
    }

private:
    Trace tableau_;
    Trace projecteur_;
};

int main() {
    Salle s;
    std::println("cours");
}
