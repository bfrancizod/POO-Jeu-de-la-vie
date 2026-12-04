#include "Tests.h"
#include "Jeu.h"
#include "RegleConway.h"

bool Tests::verifierGrille(const Grille& initiale, const Grille& attendue, int iterations)
{
    // Jeu valide aussi la limite : une valeur négative n'est jamais acceptée.
    Jeu jeu(initiale, std::make_unique<RegleConway>(), iterations);
    // Si la grille se stabilise avant la limite, elle serait aussi identique aux générations suivantes.
    while (!jeu.estTermine()) {
        jeu.avancer();
    }
    // L’attente vient du test : elle n’est pas calculée à partir du résultat du moteur.
    return jeu.getGrille().identique(attendue);
}
