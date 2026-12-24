#ifndef SICP3_CONTROLEUR_CONTROLEUR_CLAVIER_HPP
#define SICP3_CONTROLEUR_CONTROLEUR_CLAVIER_HPP

#include <SDL3/SDL.h>

namespace modele { class Chaine; }

namespace controleur {

/// Traduit les événements clavier en modifications des paramètres physiques.
class ControleurClavier {
public:
    /// Applique l'action de la touche ; retourne false si fermeture demandée.
    bool traiter(SDL_Keycode touche, modele::Chaine& chaine);
};

} // namespace controleur

#endif
