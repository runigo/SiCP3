#ifndef SICP3_INTERFACE_GRAPHIQUE_HPP
#define SICP3_INTERFACE_GRAPHIQUE_HPP

#include <SDL3/SDL.h>

#include <vector>

#include "interface/Menu.hpp"

namespace modele { class Chaine; }

namespace interface {

/// Fenêtre et rendu SDL3 : chaîne de pendules et menus de taille fixe.
class Graphique {
public:
    Graphique(int largeur = 1200, int hauteur = 700);
    ~Graphique();

    Graphique(const Graphique&) = delete;
    Graphique& operator=(const Graphique&) = delete;

    bool initialisee() const { return fenetre_ != nullptr && rendu_ != nullptr; }

    /// Traite un événement SDL3 ; retourne false si fermeture demandée.
    /// Gère aussi le redimensionnement de la fenêtre.
    bool traiterEvenement(const SDL_Event& e);

    /// Menus, pour le test de survol du contrôleur souris.
    const std::vector<Menu>& menus() const { return menus_; }

    /// Affiche les menus (taille fixe) puis la chaîne.
    /// menuSelectionne est souligné s'il est positif.
    void afficherChaine(const modele::Chaine& chaine, int menuSelectionne = -1);

private:
    /// Recalcule les ancrages des menus après redimensionnement.
    void ancrerMenus();

    SDL_Window* fenetre_ = nullptr;
    SDL_Renderer* rendu_ = nullptr;
    int largeur_;
    int hauteur_;
    std::vector<Menu> menus_;
};

} // namespace interface

#endif
