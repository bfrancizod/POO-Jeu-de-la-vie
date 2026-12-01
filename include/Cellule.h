#pragma once
#include "EtatCellule.h"

// Représente une cellule en s'appuyant sur un état vivant ou mort.
class Cellule {
private:
    // Pointeur vers un état partagé et immuable ; la cellule ne le détruit pas.
    const EtatCellule* etat;
public:
    // vivant fixe l'état initial. Sans argument, la cellule est morte.
    explicit Cellule(bool vivant = false);
    // Interroge l'état sans modifier la cellule.
    bool estVivante() const;
    // Choisit l'état vivant ou mort de cette cellule, sans changer les autres.
    void definirEtat(bool vivant);
};
