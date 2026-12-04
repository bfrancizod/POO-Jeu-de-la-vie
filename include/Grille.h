#pragma once
#include "Cellule.h"
#include <vector>

// Possède les cellules d'une grille rectangulaire, rangées par lignes.
class Grille {
private:
    int lignes; // Nombre de lignes, strictement positif.
    int colonnes; // Nombre de colonnes, strictement positif.
    bool torique; // Si vrai, les bords opposés sont reliés.
    std::vector<std::vector<Cellule>> cellules; // Chaque ligne contient ses cellules.
    // Vérifie les quatre bornes avant un accès à la matrice.
    bool coordonneesValides(int ligne, int colonne) const;
public:
    // Construit une grille morte, limitée à un million de cellules.
    // Refuse des dimensions nulles, négatives ou trop grandes.
    Grille(int lignes, int colonnes, bool torique = false);
    // Consulte ou choisit le raccordement des bords, sans changer les cellules.
    bool estTorique() const;
    void definirTorique(bool valeur);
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
    // Bloque ou débloque une case ; refuse les coordonnées hors limites.
    void definirObstacle(int ligne, int colonne, bool valeur);
    // Applique les 1 d'une grille de même taille comme masque d'obstacles.
    // Vérifie les dimensions avant toute modification ; les états sont conservés.
    void appliquerObstacles(const Grille& masque);
    // Compte les voisines vivantes parmi les huit cases qui entourent (ligne, colonne).
    // En mode classique, ignore les cases hors grille. En mode torique, rejoint
    // le bord opposé. Exclut le centre et compte chaque voisine distincte une fois.
    // Lève out_of_range si (ligne, colonne) sort de la grille.
    int compterVoisines(int ligne, int colonne) const;
    // Compare les dimensions, le mode torique, les états et les obstacles.
    // Servira à détecter qu'une grille ne change plus d'une génération à l'autre.
    bool identique(const Grille& autre) const;
};
