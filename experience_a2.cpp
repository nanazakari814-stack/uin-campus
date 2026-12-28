#include <print>
#include <string>
#include <utility>

struct Traceur {
    explicit Traceur(std::string nom)
        : nom_{std::move(nom)}
    {
        std::println("+{}", nom_);
    }

    ~Traceur() {
        std::println("-{}", nom_);
    }

    std::string nom_;
};

int main() {
    const Traceur& ref = Traceur{"prolongé"};
}
