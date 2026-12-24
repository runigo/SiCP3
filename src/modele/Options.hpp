#ifndef SICP3_MODELE_OPTIONS_HPP
#define SICP3_MODELE_OPTIONS_HPP

#include <string>

namespace modele {

/// Options de la ligne de commande, héritées des options de SiCP2.
struct Options {
    double dt = 0.0003;
    int nombre = 10;
    int solitons = 0;
    bool pause = false;
    bool aide = false;

    /// Analyse les arguments "clé valeur" (dt, nombre, soliton, aide...).
    static Options analyser(int argc, char* argv[]);
};

} // namespace modele

#endif
