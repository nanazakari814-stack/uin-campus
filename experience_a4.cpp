#include <memory>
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
    auto p = std::make_unique<Traceur>("dynamique");
}
