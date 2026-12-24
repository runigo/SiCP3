#ifndef SICP3_MODELE_CHAINE_HPP
#define SICP3_MODELE_CHAINE_HPP

#include <vector>

#include "modele/Pendule.hpp"

namespace modele {

/// Conditions aux limites de la chaîne, héritées de SiCP2.
enum class Limite { Fixe, Libre, Periodique };

/// Paramètres physiques globaux de la chaîne.
struct Systeme {
    double masse = 1.0;
    double gravitation = 9.81;
    double dissipation = 0.0;
    double couplage = 1.0;
    Limite limite = Limite::Fixe;
};

/// Chaîne de pendules couplés, discrétisation de l'équation de Sine-Gordon.
class Chaine {
public:
    explicit Chaine(int nombre = 10);

    int nombre() const { return static_cast<int>(pendules_.size()); }
    const Pendule& pendule(int i) const { return pendules_[i]; }
    Pendule& pendule(int i) { return pendules_[i]; }

    /// Fait évoluer tous les pendules d'un pas de temps dt.
    void evoluer(double dt);

    void initialiser(double angleInitial);

    /// Paramètres physiques modifiables par le contrôleur clavier.
    Systeme& systeme() { return systeme_; }

private:
    std::vector<Pendule> pendules_;
    Systeme systeme_;
};

} // namespace modele

#endif
