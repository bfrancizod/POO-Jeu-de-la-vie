#include "Jeu.h"
#include <stdexcept>
#include <utility>

Jeu::Jeu(Grille grille, std::unique_ptr<Regle> regle, int maxIterations)
    : grille(std::move(grille)), regle(std::move(regle)), iteration(0),
      maxIterations(maxIterations), stable(false)
{
    // move transfère la propriété des objets reçus, sans nouvelle allocation.
    // this->regle désigne l'attribut, car le paramètre porte le même nom.
    if (!this->regle) {
        throw std::invalid_argument("La regle du jeu ne peut pas etre nulle.");
    }
    if (maxIterations < 0) {
        throw std::invalid_argument("La limite d'iterations ne peut pas etre negative.");
    }
}

const Grille& Jeu::getGrille() const
{
    // La référence const permet aux vues de lire la grille sans copie ni modification.
    return grille;
}

int Jeu::getIteration() const
{
    return iteration;
}

bool Jeu::estTermine() const
{
    return stable || iteration >= maxIterations;
}

bool Jeu::estStable() const
{
    return stable;
}

void Jeu::avancer()
{
    if (estTermine()) {
        return;
    }
    Grille grilleSuivante(grille.getLignes(), grille.getColonnes(), grille.estTorique());
    // Toutes les lectures portent sur l'ancienne grille. Aucune cellule calculée
    // ne peut influencer les autres cellules de la même génération.
    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            const Cellule& cellule = grille.cellule(ligne, colonne);
            bool vivant = cellule.estVivante();
            if (!cellule.estObstacle()) {
                int nbVoisines = grille.compterVoisines(ligne, colonne);
                vivant = regle->calculer(vivant, nbVoisines);
            }
            // Copier l'état AVANT de bloquer la nouvelle cellule : un obstacle
            // vivant reste vivant, un obstacle mort reste mort, sans appel à la règle.
            grilleSuivante.definirEtat(ligne, colonne, vivant);
            grilleSuivante.definirObstacle(ligne, colonne, cellule.estObstacle());
        }
    }
    // Comparer avant le remplacement, sinon on comparerait la grille à elle-même.
    stable = grille.identique(grilleSuivante);
    grille = std::move(grilleSuivante);
    ++iteration; // Une seule incrémentation pour la grille entière.
}

bool Jeu::placerMotif(int ligne, int colonne, const std::vector<std::pair<int, int>>& motif)
{
    if (iteration >= maxIterations || motif.empty()
        || ligne < 0 || ligne >= grille.getLignes()
        || colonne < 0 || colonne >= grille.getColonnes()) {
        return false;
    }
    // Tout vérifier AVANT de modifier. Même en mode torique, le motif ne se
    // replie pas sur l'autre bord : une pose partielle serait difficile à prévoir.
    // Chaque paire contient un décalage : first pour la ligne, second pour la colonne.
    for (const auto& position : motif) {
        int decalageLigne = position.first;
        int decalageColonne = position.second;
        // Comparer avant l'addition évite aussi un débordement d'entier.
        if (decalageLigne < 0 || decalageLigne >= grille.getLignes() - ligne
            || decalageColonne < 0 || decalageColonne >= grille.getColonnes() - colonne) {
            return false;
        }
        if (grille.cellule(ligne + decalageLigne, colonne + decalageColonne).estObstacle()) {
            return false;
        }
    }
    for (const auto& position : motif) {
        grille.definirEtat(ligne + position.first, colonne + position.second, true);
    }
    stable = false; // Le nouvel apport de cellules doit pouvoir évoluer.
    return true;
}
