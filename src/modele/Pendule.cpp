#include "modele/Pendule.hpp"

#include <cmath>

namespace modele {

Pendule::Pendule(double angle, double vitesse)
    : angle_(angle), vitesse_(vitesse), acceleration_(0.0) {}

void Pendule::setPosition(double angle, double vitesse) {
    angle_ = angle;
    vitesse_ = vitesse;
}

void Pendule::evoluer(double dt, double couple, double force) {
    acceleration_ = couple - std::sin(angle_) + force;
    vitesse_ += acceleration_ * dt;
    angle_ += vitesse_ * dt;
}

} // namespace modele
