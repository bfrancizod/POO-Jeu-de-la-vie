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
