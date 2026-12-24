#include "controleur/ControleurClavier.hpp"

#include "modele/Chaine.hpp"

namespace controleur {

bool ControleurClavier::traiter(SDL_Keycode touche, modele::Chaine& chaine) {
    modele::Systeme& s = chaine.systeme();
    switch (touche) {
        case SDLK_ESCAPE:
            return false;
        case SDLK_A: // augmenter le couplage
            s.couplage *= 1.1;
            break;
        case SDLK_Q: // diminuer le couplage
            s.couplage /= 1.1;
            break;
        case SDLK_Z: // augmenter la masse
            s.masse *= 1.1;
            break;
        case SDLK_S: // diminuer la masse
            s.masse /= 1.1;
            break;
        case SDLK_E: // diminuer la dissipation
            s.dissipation /= 1.1;
            break;
        case SDLK_D: // augmenter la dissipation
            s.dissipation *= 1.1;
            break;
        case SDLK_T: // augmenter la gravitation
            s.gravitation *= 1.1;
            break;
        case SDLK_G: // diminuer la gravitation
            s.gravitation /= 1.1;
            break;
        case SDLK_W: // limites périodiques
            s.limite = modele::Limite::Periodique;
            break;
        case SDLK_X: // extrémités libres
            s.limite = modele::Limite::Libre;
            break;
        case SDLK_C: // extrémités fixes
            s.limite = modele::Limite::Fixe;
            break;
        default:
            break;
    }
    return true;
}

} // namespace controleur
