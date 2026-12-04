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
            int nbVoisines = grille.compterVoisines(ligne, colonne);
            bool vivant = grille.cellule(ligne, colonne).estVivante();
            grilleSuivante.definirEtat(ligne, colonne, regle->calculer(vivant, nbVoisines));
        }
    }
    // Comparer avant le remplacement, sinon on comparerait la grille à elle-même.
    stable = grille.identique(grilleSuivante);
    grille = std::move(grilleSuivante);
    ++iteration; // Une seule incrémentation pour la grille entière.
}
