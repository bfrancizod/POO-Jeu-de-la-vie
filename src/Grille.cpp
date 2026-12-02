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

int Grille::getLignes() const
{
    return lignes;
}

int Grille::getColonnes() const
{
    return colonnes;
}

bool Grille::coordonneesValides(int ligne, int colonne) const
{
    return ligne >= 0 && ligne < lignes && colonne >= 0 && colonne < colonnes;
}

const Cellule& Grille::cellule(int ligne, int colonne) const
{
    if (!coordonneesValides(ligne, colonne)) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }
    return cellules[ligne][colonne];
}

void Grille::definirEtat(int ligne, int colonne, bool vivant)
{
    // Vérifier avant d'accéder à la matrice : un accès hors limites serait un bug grave.
    if (!coordonneesValides(ligne, colonne)) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }
    // On délègue à la cellule : c'est elle qui choisit l'état partagé vivant ou mort.
    cellules[ligne][colonne].definirEtat(vivant);
}
