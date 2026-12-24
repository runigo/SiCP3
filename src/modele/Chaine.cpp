#include "modele/Chaine.hpp"

#include <cmath>

namespace modele {

Chaine::Chaine(int nombre)
    : pendules_(nombre > 0 ? nombre : 1) {}

void Chaine::initialiser(double angleInitial) {
    for (Pendule& p : pendules_) {
        p.setPosition(angleInitial, 0.0);
    }
}

void Chaine::evoluer(double dt) {
    // Couplage discret : laplacien des angles entre voisins.
    // Une copie des angles est nécessaire pour évaluer tous les couples
    // avant d'intégrer.
    const std::size_t n = pendules_.size();
    std::vector<double> angles(n);
    for (std::size_t i = 0; i < n; ++i) {
        angles[i] = pendules_[i].angle();
    }

    for (std::size_t i = 0; i < n; ++i) {
        // Voisins selon les conditions aux limites.
        double gauche = 0.0;   // limite fixe par défaut
        double droite = 0.0;
        if (i > 0) {
            gauche = angles[i - 1];
        } else if (systeme_.limite == Limite::Libre) {
            gauche = angles[i];
        } else if (systeme_.limite == Limite::Periodique) {
            gauche = angles.back();
        }
        if (i + 1 < n) {
            droite = angles[i + 1];
        } else if (systeme_.limite == Limite::Libre) {
            droite = angles[i];
        } else if (systeme_.limite == Limite::Periodique) {
            droite = angles.front();
        }

        double couple = systeme_.couplage * (gauche + droite - 2.0 * angles[i]);
        double force = -systeme_.gravitation * systeme_.masse;
        pendules_[i].evoluer(dt, couple, force);

        // Dissipation appliquée à la vitesse.
        if (systeme_.dissipation > 0.0) {
            pendules_[i].setPosition(pendules_[i].angle(),
                pendules_[i].vitesse() * (1.0 - systeme_.dissipation * dt));
        }
    }
}

} // namespace modele
