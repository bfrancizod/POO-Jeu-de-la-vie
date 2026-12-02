#pragma once
#include "Cellule.h"
#include <vector>

// Possède les cellules d'une grille rectangulaire, rangées par lignes.
class Grille {
private:
    int lignes; // Nombre de lignes, strictement positif.
    int colonnes; // Nombre de colonnes, strictement positif.
    std::vector<std::vector<Cellule>> cellules; // Chaque ligne contient ses cellules.
public:
    // Construit une grille morte, limitée à un million de cellules.
    // Refuse des dimensions nulles, négatives ou trop grandes.
    Grille(int lignes, int colonnes);
};
