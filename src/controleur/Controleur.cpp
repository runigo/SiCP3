#include "controleur/Controleur.hpp"

#include <SDL3/SDL.h>

#include <iostream>

#include "controleur/ControleurClavier.hpp"
#include "interface/Graphique.hpp"
#include "modele/Chaine.hpp"
#include "modele/Options.hpp"

namespace controleur {

int Controleur::argc = 0;
char** Controleur::argv = nullptr;

int Controleur::executer() {
    const modele::Options options = modele::Options::analyser(argc, argv);

    interface::Graphique graphique;
    if (!graphique.initialisee()) {
        return 1;
    }

    modele::Chaine chaine(options.nombre);
    chaine.initialiser(0.1);

    ControleurClavier clavier;

    bool enMarche = true;
    while (enMarche) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_KEY_DOWN) {
                enMarche = clavier.traiter(e.key.key, chaine);
            }
            if (!graphique.traiterEvenement(e)) {
                enMarche = false;
            }
        }
        for (int i = 0; i < 60; ++i) {
            chaine.evoluer(options.dt);
        }
        graphique.afficherChaine(chaine);
        SDL_Delay(160);
    }
    return 0;
}

} // namespace controleur
