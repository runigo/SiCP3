#ifndef SICP3_MODELE_PENDULE_HPP
#define SICP3_MODELE_PENDULE_HPP

namespace modele {

/// État d'un pendule : angle, vitesse angulaire et accélération.
class Pendule {
public:
    Pendule(double angle = 0.0, double vitesse = 0.0);

    double angle() const { return angle_; }
    double vitesse() const { return vitesse_; }
    double acceleration() const { return acceleration_; }

    void setPosition(double angle, double vitesse);

    /// Intègre une itération de l'équation du pendule couple (Sine-Gordon).
    /// couple : couplage avec les voisins ; force : excitations et gravitation.
    void evoluer(double dt, double couple, double force);

private:
    double angle_;
    double vitesse_;
    double acceleration_;
};

} // namespace modele

#endif
