#ifndef SICP3_CONTROLEUR_CONTROLEUR_HPP
#define SICP3_CONTROLEUR_CONTROLEUR_HPP

namespace controleur {

/// Coordonne modele, interface et boucle principale SDL3.
class Controleur {
public:
    static int argc;
    static char** argv;

    int executer();
};

} // namespace controleur

#endif
