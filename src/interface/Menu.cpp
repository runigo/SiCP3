#include "interface/Menu.hpp"

namespace interface {

Menu::Menu(float x, float y, float largeur, float hauteur, SDL_Color couleur)
    : rect_{x, y, largeur, hauteur}, couleur_(couleur) {}

void Menu::dessiner(SDL_Renderer* rendu) const {
    SDL_SetRenderDrawColor(rendu, couleur_.r, couleur_.g, couleur_.b, couleur_.a);
    SDL_RenderFillRect(rendu, &rect_);
}

void Menu::positionner(float x, float y) {
    rect_.x = x;
    rect_.y = y;
}

} // namespace interface
