#include <iostream>

#include "controleur/Controleur.hpp"
#include "modele/Options.hpp"

int main(int argc, char* argv[]) {
    const modele::Options options = modele::Options::analyser(argc, argv);
    if (options.aide) {
        std::cout << "SiCP3, simulateur de chaine de pendules\n"
                  << "Options : dt, nombre, soliton, modePause, aide\n";
        return 0;
    }

    controleur::Controleur controleur;
    controleur::Controleur::argc = argc;
    controleur::Controleur::argv = argv;
    return controleur.executer();
}
