#include "interface/Graphique.hpp"

#include <cmath>

#include "modele/Chaine.hpp"

namespace interface {

Graphique::Graphique(int largeur, int hauteur)
    : largeur_(largeur), hauteur_(hauteur) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init a echoue : %s", SDL_GetError());
        return;
    }
    // La fenêtre est redimensionnable : les menus gardent leur taille fixe.
    if (!SDL_CreateWindowAndRenderer("SiCP3", largeur_, hauteur_,
                                      SDL_WINDOW_RESIZABLE, &fenetre_, &rendu_)) {
        SDL_Log("SDL_CreateWindowAndRenderer a echoue : %s", SDL_GetError());
        SDL_Quit();
        return;
    }

    // Menus de taille fixe en pixels (ne dépendent pas de la fenêtre).
    menus_.emplace_back(0.0f, 0.0f, 320.0f, 600.0f, SDL_Color{60, 60, 90, 255});
    menus_.emplace_back(0.0f, 0.0f, 280.0f, 300.0f, SDL_Color{90, 60, 60, 255});
    menus_.emplace_back(0.0f, 0.0f, 200.0f, 150.0f, SDL_Color{60, 90, 60, 255});
    ancrerMenus();
}

Graphique::~Graphique() {
    if (rendu_) {
        SDL_DestroyRenderer(rendu_);
    }
    if (fenetre_) {
        SDL_DestroyWindow(fenetre_);
    }
    if (SDL_WasInit(SDL_INIT_VIDEO)) {
        SDL_Quit();
    }
}

void Graphique::ancrerMenus() {
    // Ancrage : haut gauche, bord droit haut, bord droit milieu de hauteur.
    if (menus_.size() < 3) {
        return;
    }
    menus_[0].positionner(0.0f, 0.0f);
    menus_[1].positionner(static_cast<float>(largeur_) - menus_[1].largeur(), 0.0f);
    menus_[2].positionner(static_cast<float>(largeur_) - menus_[2].largeur(),
                          static_cast<float>(hauteur_) / 2.0f);
}

bool Graphique::traiterEvenement(const SDL_Event& e) {
    if (e.type == SDL_EVENT_QUIT) {
        return false;
    }
    if (e.type == SDL_EVENT_WINDOW_RESIZED) {
        largeur_ = e.window.data1;
        hauteur_ = e.window.data2;
        ancrerMenus();
    }
    return true;
}

void Graphique::afficherChaine(const modele::Chaine& chaine, int menuSelectionne) {
    SDL_SetRenderDrawColor(rendu_, 20, 20, 40, 255);
    SDL_RenderClear(rendu_);

    // Menus de taille fixe.
    for (std::size_t i = 0; i < menus_.size(); ++i) {
        menus_[i].dessiner(rendu_);
        if (static_cast<int>(i) == menuSelectionne) {
            // Soulignage du menu sélectionné.
            SDL_SetRenderDrawColor(rendu_, 255, 255, 255, 255);
            const SDL_FRect& r = menus_[i].rect();
            const SDL_FRect bas = { r.x, r.y + r.h - 4.0f, r.w, 4.0f };
            SDL_RenderFillRect(rendu_, &bas);
        }
    }

    // La zone graphique occupe la place restante, à droite du menu gauche.
    const double gauche = menus_.empty() ? 0.0 : menus_[0].largeur();
    const double largeurZone = largeur_ - gauche - 20.0;
    const int n = chaine.nombre();
    const double marge = 40.0;
    const double pasX = (n > 1)
        ? (largeurZone - 2.0 * marge) / (n - 1)
        : 0.0;
    const double ySupport = hauteur_ / 4.0;
    const double longueur = hauteur_ / 3.0;

    // Support.
    SDL_SetRenderDrawColor(rendu_, 200, 200, 220, 255);
    SDL_RenderLine(rendu_, gauche + marge, ySupport,
                   gauche + largeurZone - marge, ySupport);

    // Pendules : tiges et masses.
    SDL_SetRenderDrawColor(rendu_, 255, 220, 120, 255);
    for (int i = 0; i < n; ++i) {
        const double x = gauche + marge + i * pasX;
        const double xBoule = x + std::sin(chaine.pendule(i).angle()) * longueur;
        const double yBoule = ySupport + std::cos(chaine.pendule(i).angle()) * longueur;
        SDL_RenderLine(rendu_, x, ySupport, xBoule, yBoule);

        const SDL_FRect boule = { static_cast<float>(xBoule - 5.0),
                                  static_cast<float>(yBoule - 5.0), 10.0f, 10.0f };
        SDL_RenderFillRect(rendu_, &boule);
    }

    SDL_RenderPresent(rendu_);
}

} // namespace interface
