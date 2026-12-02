#include "Grille.h"
#include <stdexcept>

Grille::Grille(int lignes, int colonnes) : lignes(lignes), colonnes(colonnes)
{
    // Vérifier avant toute allocation : une taille négative serait convertie
    // en un entier positif énorme. 1LL évite un débordement lors du produit.
    if (lignes <= 0 || colonnes <= 0 || 1LL * lignes * colonnes > 1000000) {
        throw std::invalid_argument("Dimensions invalides : maximum 1 000 000 cellules.");
    }
    cellules.resize(lignes);
    for (int ligne = 0; ligne < lignes; ++ligne) {
        // Chaque nouvelle Cellule est morte grâce à son constructeur par défaut.
        cellules[ligne].resize(colonnes);
    }
}
