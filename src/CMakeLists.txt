# Bibliothèque modèle : dépend uniquement de la bibliothèque standard C++.
add_library(modele
  modele/Pendule.cpp
  modele/Chaine.cpp
  modele/Options.cpp
)
target_include_directories(modele PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

find_package(SDL3 CONFIG QUIET)
if(NOT SDL3_FOUND)
  message(WARNING "SDL3 non trouvée : la cible sicp3 ne sera pas construite.")
  return()
endif()

add_executable(sicp3
  main.cpp
  controleur/Controleur.cpp
  controleur/ControleurClavier.cpp
  controleur/ControleurSouris.cpp
  controleur/Projection.cpp
  controleur/Principale.cpp
  interface/Interface.cpp
  interface/Graphique.cpp
  interface/Menu.cpp
  interface/Graphe.cpp
  interface/Commandes.cpp
  interface/Capteurs.cpp
  interface/Horloge.cpp
  interface/Vecteur.cpp
)
target_link_libraries(sicp3 PRIVATE modele SDL3::SDL3)
