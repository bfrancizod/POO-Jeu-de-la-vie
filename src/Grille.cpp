#include "Grille.h"
#include <stdexcept>
#include <utility>

Grille::Grille(int lignes, int colonnes, bool torique)
    : lignes(lignes), colonnes(colonnes), torique(torique)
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

bool Grille::estTorique() const
{
    return torique;
}

void Grille::definirTorique(bool valeur)
{
    torique = valeur;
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

void Grille::definirObstacle(int ligne, int colonne, bool valeur)
{
    if (!coordonneesValides(ligne, colonne)) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }
    cellules[ligne][colonne].definirObstacle(valeur);
}

void Grille::appliquerObstacles(const Grille& masque)
{
    if (lignes != masque.lignes || colonnes != masque.colonnes) {
        throw std::invalid_argument("Le masque d'obstacles doit avoir les dimensions de la grille.");
    }
    // Ici, un 1 du masque signifie « bloquée », pas « rendre la cellule vivante ».
    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            definirObstacle(ligne, colonne, masque.cellule(ligne, colonne).estVivante());
        }
    }
}

int Grille::compterVoisines(int ligne, int colonne) const
{
    if (!coordonneesValides(ligne, colonne)) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }
    int nbVoisines = 0;
    // Au maximum huit voisines. Sur les petites grilles toriques, plusieurs
    // décalages peuvent mener à la même case : on mémorise les cases visitées.
    std::pair<int, int> visitees[8];
    int nbVisitees = 0;
    // On parcourt le carré 3x3 centré sur la cellule : décalages de -1, 0 et +1.
    for (int decalageLigne = -1; decalageLigne <= 1; ++decalageLigne) {
        for (int decalageColonne = -1; decalageColonne <= 1; ++decalageColonne) {
            // Le décalage (0, 0) est la cellule elle-même : on ne la compte pas.
            if (decalageLigne == 0 && decalageColonne == 0) {
                continue;
            }
            int ligneVoisine = ligne + decalageLigne;
            int colonneVoisine = colonne + decalageColonne;
            if (torique) {
                // Ajouter la dimension avant le modulo évite un indice négatif.
                ligneVoisine = (ligneVoisine + lignes) % lignes;
                colonneVoisine = (colonneVoisine + colonnes) % colonnes;
                if (ligneVoisine == ligne && colonneVoisine == colonne) {
                    continue;
                }
                bool dejaVisitee = false;
                for (int indice = 0; indice < nbVisitees; ++indice) {
                    if (visitees[indice] == std::make_pair(ligneVoisine, colonneVoisine)) {
                        dejaVisitee = true;
                        break; // La case est déjà comptée : inutile de poursuivre la recherche.
                    }
                }
                if (dejaVisitee) {
                    continue;
                }
                visitees[nbVisitees] = {ligneVoisine, colonneVoisine};
                ++nbVisitees;
            }
            // En mode classique, on ignore simplement les cases hors de la grille.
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
    if (lignes != autre.lignes || colonnes != autre.colonnes || torique != autre.torique) {
        return false;
    }
    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            // On compare les états et le masque. Une classe peut lire les attributs
            // privés d'un autre objet de la même classe : autre.cellules est autorisé.
            if (cellules[ligne][colonne].estVivante()
                != autre.cellules[ligne][colonne].estVivante()
                || cellules[ligne][colonne].estObstacle() != autre.cellules[ligne][colonne].estObstacle()) {
                return false;
            }
        }
    }
    return true;
}
