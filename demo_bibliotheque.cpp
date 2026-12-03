#include "uincampus/calculs.hpp"

#include <array>
#include <print>

int main()
{
    const std::array notes{12.0, 14.0, 16.0};

    std::println("Somme : {}", uin::somme(notes));
    std::println("Moyenne : {:.2f}", uin::moyenne(notes));
    std::println("Moyenne arrondie : {:.2f}",
                 uin::arrondir(uin::moyenne(notes)));
}
