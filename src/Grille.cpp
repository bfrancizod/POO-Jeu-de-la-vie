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

int Grille::compterVoisines(int ligne, int colonne) const
{
    if (!coordonneesValides(ligne, colonne)) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }
    int nbVoisines = 0;
    // On parcourt le carré 3x3 centré sur la cellule : décalages de -1, 0 et +1.
    for (int decalageLigne = -1; decalageLigne <= 1; ++decalageLigne) {
        for (int decalageColonne = -1; decalageColonne <= 1; ++decalageColonne) {
            // Le décalage (0, 0) est la cellule elle-même : on ne la compte pas.
            if (decalageLigne == 0 && decalageColonne == 0) {
                continue;
            }
            int ligneVoisine = ligne + decalageLigne;
            int colonneVoisine = colonne + decalageColonne;
            // Au bord, une case voisine peut sortir de la grille : on l'ignore.
            if (coordonneesValides(ligneVoisine, colonneVoisine)
                && cellules[ligneVoisine][colonneVoisine].estVivante()) {
                ++nbVoisines;
            }
        }
    }
    return nbVoisines;
}

bool Grille::identique(const Grille& autre) const
{
    // Deux grilles de dimensions différentes ne peuvent pas être identiques.
    // Ce test vient en premier : il évite de lire hors des limites de l'autre grille.
    if (lignes != autre.lignes || colonnes != autre.colonnes) {
        return false;
    }
    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            // On compare seulement vivant ou mort. Une classe peut lire les attributs
            // privés d'un autre objet de la même classe : autre.cellules est autorisé.
            if (cellules[ligne][colonne].estVivante()
                != autre.cellules[ligne][colonne].estVivante()) {
                return false;
            }
        }
    }
    return true;
}
