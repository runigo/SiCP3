#include <cassert>
#include <cmath>

#include "modele/Pendule.hpp"

// Test : évolution d'un pendule isolé sans couplage ni force
// (couple = 0, force = 0, angle initial non nul).
int main() {
    modele::Pendule p(0.1, 0.0);
    assert(p.angle() == 0.1);
    assert(p.vitesse() == 0.0);

    // Un pas de temps : couple nul, force nulle, gravitation absente.
    // Le terme -sin(angle) ramène le pendule vers 0 : angle et vitesse
    // deviennent négatifs.
p.evoluer(0.001, 0.0, 0.0);
assert(p.vitesse() < 0.0);
assert(p.angle() < 0.1);
assert(std::abs(p.angle() - 0.1) < 1e-3);

    return 0;
}
