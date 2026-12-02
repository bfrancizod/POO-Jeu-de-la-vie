#pragma once
#include "Cellule.h"
#include <vector>

// Possède les cellules d'une grille rectangulaire, rangées par lignes.
class Grille {
private:
    int lignes; // Nombre de lignes, strictement positif.
    int colonnes; // Nombre de colonnes, strictement positif.
    std::vector<std::vector<Cellule>> cellules; // Chaque ligne contient ses cellules.
    // Vérifie les quatre bornes avant un accès à la matrice.
    bool coordonneesValides(int ligne, int colonne) const;
public:
    // Construit une grille morte, limitée à un million de cellules.
    // Refuse des dimensions nulles, négatives ou trop grandes.
    Grille(int lignes, int colonnes);
    // Renvoient les dimensions sans modifier la grille.
    int getLignes() const;
    int getColonnes() const;
    // Consulte (ligne, colonne), à partir de zéro, sans copier ni modifier la cellule.
    // Lève out_of_range si les coordonnées sortent de la grille.
    const Cellule& cellule(int ligne, int colonne) const;
    // Choisit l'état vivant ou mort de la cellule (ligne, colonne), à partir de zéro.
    // Les autres cellules ne changent pas. Lève out_of_range si les coordonnées
    // sortent de la grille.
    void definirEtat(int ligne, int colonne, bool vivant);
    // Compte les voisines vivantes parmi les huit cases qui entourent (ligne, colonne).
    // La cellule elle-même n'est pas comptée. Les bords ne se rejoignent pas :
    // une case hors de la grille est simplement ignorée.
    // Lève out_of_range si (ligne, colonne) sort de la grille.
    int compterVoisines(int ligne, int colonne) const;
    // Compare deux grilles : mêmes dimensions et mêmes cellules vivantes aux mêmes places.
    // Servira à détecter qu'une grille ne change plus d'une génération à l'autre.
    bool identique(const Grille& autre) const;
};
