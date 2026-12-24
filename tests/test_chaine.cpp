#include <cassert>
#include <cmath>

#include "modele/Chaine.hpp"

// Test : chaîne de 2 pendules, initialisation et évolution.
int main() {
    modele::Chaine c(2);
    assert(c.nombre() == 2);

    c.initialiser(0.5);
    for (int i = 0; i < c.nombre(); ++i) {
        assert(std::abs(c.pendule(i).angle() - 0.5) < 1e-12);
        assert(c.pendule(i).vitesse() == 0.0);
    }

    c.evoluer(0.001);
    for (int i = 0; i < c.nombre(); ++i) {
        assert(std::abs(c.pendule(i).vitesse()) > 0.0);
        assert(std::isfinite(c.pendule(i).angle()));
    }

    return 0;
}
