#ifndef SICP3_CONTROLEUR_CONTROLEUR_SOURIS_HPP
#define SICP3_CONTROLEUR_CONTROLEUR_SOURIS_HPP

#include <SDL3/SDL.h>

#include <vector>

namespace interface { class Menu; }

namespace modele { struct Systeme; }

namespace controleur {

/// Traduit les événements souris en sélection et réglage des paramètres.
class ControleurSouris {
public:
    /// Traite un événement souris ; retourne le menu sélectionné (-1 si aucun).
    int traiter(const SDL_Event& e, const std::vector<interface::Menu>& menus,
                modele::Systeme& systeme);

private:
    int menuSelectionne_ = -1;
};

} // namespace controleur

#endif
