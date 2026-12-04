#include "Tests.h"
#include "Jeu.h"
#include "RegleConway.h"

bool Tests::verifierGrille(const Grille& initiale, const Grille& attendue, int iterations)
{
    // Jeu valide aussi la limite : une valeur négative n'est jamais acceptée.
    Jeu jeu(initiale, std::make_unique<RegleConway>(), iterations);
    while (!jeu.estTermine()) {
        jeu.avancer();
    }
    return jeu.getGrille().identique(attendue);
}
