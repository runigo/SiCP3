#include "controleur/ControleurSouris.hpp"

#include "interface/Menu.hpp"
#include "modele/Chaine.hpp"

namespace controleur {

int ControleurSouris::traiter(const SDL_Event& e,
                              const std::vector<interface::Menu>& menus,
                              modele::Systeme& systeme) {
    switch (e.type) {
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            menuSelectionne_ = -1;
            const SDL_Point point = { static_cast<int>(e.button.x),
                                      static_cast<int>(e.button.y) };
            for (std::size_t i = 0; i < menus.size(); ++i) {
                const SDL_FRect& r = menus[i].rect();
                if (e.button.x >= r.x && e.button.x < r.x + r.w &&
                    e.button.y >= r.y && e.button.y < r.y + r.h) {
                    menuSelectionne_ = static_cast<int>(i);
                    break;
                }
            }
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_UP:
            menuSelectionne_ = -1;
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            if (menuSelectionne_ >= 0) {
                const double sens = (e.wheel.y > 0) ? 1.1 : (1.0 / 1.1);
                switch (menuSelectionne_) {
                    case 0: // couplage
                        systeme.couplage *= sens;
                        break;
                    case 1: // masse
                        systeme.masse *= sens;
                        break;
                    case 2: // gravitation
                        systeme.gravitation *= sens;
                        break;
                    default:
                        break;
                }
            }
            break;
        default:
            break;
    }
    return menuSelectionne_;
}

} // namespace controleur
