#pragma once
#include "EtatCellule.h"

// Représente une cellule en s'appuyant sur un état vivant ou mort.
class Cellule {
private:
    // Pointeur vers un état partagé et immuable ; la cellule ne le détruit pas.
    const EtatCellule* etat;
    bool obstacle; // Un obstacle garde son état vivant ou mort pendant la simulation.
public:
    // vivant fixe l'état initial. Sans argument, la cellule est morte.
    explicit Cellule(bool vivant = false);
    // Interroge l'état sans modifier la cellule.
    bool estVivante() const;
    // Consulte ou configure le blocage de la cellule, sans changer son état.
    bool estObstacle() const;
    void definirObstacle(bool valeur);
    // Choisit l'état vivant ou mort, sauf si la cellule est un obstacle.
    void definirEtat(bool vivant);
};
