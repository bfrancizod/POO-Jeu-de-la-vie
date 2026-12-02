#pragma once
#include "Regle.h"

// Applique les règles de Conway sans connaître la grille ni l'affichage.
class RegleConway : public Regle {
public:
    // vivant est l'état actuel ; nbVoisines est compris entre 0 et 8.
    // Renvoie true si la cellule sera vivante à la génération suivante.
    bool calculer(bool vivant, int nbVoisines) const override;
};
