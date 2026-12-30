#include "uincampus/import_notes.hpp"

#include <cassert>
#include <string>
#include <vector>

int main() {
    // Test 1 : import valide
    uin::Carnet carnet;

    const std::vector<std::string> lignesValides{
        "ETU001;UE101;15.5",
        "ETU002;UE102;12",
        "ETU003;UE103;18"
    };

    carnet.importer(lignesValides);

    assert(carnet.taille() == 3);

    // Test 2 : import invalide
    const std::vector<std::string> lignesInvalides{
        "ETU004;UE104;14",
        "ETU005;UE105;25",
        "ETU006;UE106;abc"
    };

    bool exceptionLevee = false;

    try {
        carnet.importer(lignesInvalides);
    } catch (const uin::ImportInvalide& erreur) {
        exceptionLevee = true;
        assert(erreur.erreurs().size() == 2);
    }

    assert(exceptionLevee);

    // Vérifier que le carnet n'a pas été modifié
    assert(carnet.taille() == 3);

    return 0;
}
