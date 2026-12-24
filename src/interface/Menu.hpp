#ifndef SICP3_INTERFACE_MENU_HPP
#define SICP3_INTERFACE_MENU_HPP

#include <SDL3/SDL.h>

namespace interface {

/// Menu rectangulaire de dimensions fixes, ancré à une position donnée.
class Menu {
public:
    Menu(float x, float y, float largeur, float hauteur, SDL_Color couleur);

    /// Dessine le menu à sa position courante.
    void dessiner(SDL_Renderer* rendu) const;

    /// Déplace l'ancrage du menu (appelé lors d'un redimensionnement).
    void positionner(float x, float y);

    float largeur() const { return rect_.w; }
    float hauteur() const { return rect_.h; }
    
    const SDL_FRect& rect() const { return rect_; }

private:
    SDL_FRect rect_;
    SDL_Color couleur_;
};

} // namespace interface

#endif
