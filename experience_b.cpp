#include <print>
#include <stdexcept>
#include <exception>
#include <string>
#include <utility>

struct Traceur {
    explicit Traceur(std::string nom)
        : nom_{std::move(nom)}
    {
        std::println("+ construction de {}", nom_);
    }

    ~Traceur() {
        std::println("- destruction de {}", nom_);
    }

    std::string nom_;
};

class Fragile {
public:
    explicit Fragile(bool echouer)
        : premier_{"premier"}, second_{"second"}
    {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }

    ~Fragile() {
        std::println("corps du destructeur de Fragile");
    }

private:
    Traceur premier_;
    Traceur second_;
};

int main()
{
    try {
        Fragile f{false};
    }
    catch (const std::exception& e) {
        std::println("exception : {}", e.what());
    }
}
