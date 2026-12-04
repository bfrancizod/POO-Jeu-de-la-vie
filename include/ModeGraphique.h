#pragma once
#include "ModeExecution.h"
#include <SFML/Graphics.hpp>

// Affiche le même moteur que la console ; SFML reste limité à cette vue.
class ModeGraphique : public ModeExecution {
private:
    int delaiMs; // Intervalle entre deux générations, borné à [20, 5000] ms.
    sf::RenderWindow fenetre; // Ressource libérée automatiquement à la destruction.
    // Dessine la grille sans la modifier ; les colonnes donnent x, les lignes donnent y.
    void afficher(const Grille& grille);
    // Traite les touches de vitesse et la fermeture ; faux signifie qu'il faut quitter.
    // Le moteur reçoit les placements ; l'horloge repart après une pose réussie.
    bool traiterEvenements(Jeu& jeu, sf::Clock& horloge);
    // Choisit le motif 1/2/3 et convertit la souris en ancre dans la grille.
    bool placerMotif(Jeu& jeu, int numero);
public:
    // Fixe le délai initial, sans ouvrir de fenêtre avant executer.
    explicit ModeGraphique(int delaiMs = 200);
    // Affiche t=0, anime automatiquement et garde la fenêtre réactive après la fin.
    void executer(Jeu& jeu) override;
};
