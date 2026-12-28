#include "uincampus/tableau_notes.hpp"

#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

int main()
{
    // Vérification des propriétés de copie et de déplacement
    static_assert(std::is_copy_constructible_v<TableauNotes>);
    static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
    static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);

    // Création et remplissage d'un tableau
    TableauNotes a{3};
    a[0] = 12.0;
    a[1] = 15.0;
    a[2] = 9.0;

    // Copie
    TableauNotes b = a;
    b[0] = 20.0;
    assert(a[0] == 12.0);

    // Affectation par copie
    TableauNotes c{1};
    c = a;
    assert(c.taille() == 3 && c[2] == 9.0);

    // Auto-affectation
    c = c;
    assert(c.taille() == 3 && c[2] == 9.0);

    // Déplacement
    TableauNotes d = std::move(c);
    assert(d.taille() == 3 && c.taille() == 0);

    // Affectation par déplacement
    TableauNotes e{2};
    e = std::move(d);
    assert(e.taille() == 3 && d.taille() == 0);

    // Auto-affectation par déplacement
    e = std::move(e);
    assert(e.taille() == 3);

    // Stockage dans un vector avec réallocations
    std::vector<TableauNotes> v;

    for (int i = 0; i < 100; ++i) {
        v.push_back(TableauNotes{50});
    }

    assert(v.size() == 100);

    return 0;
}
