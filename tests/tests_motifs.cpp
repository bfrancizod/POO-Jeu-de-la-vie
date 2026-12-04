#include "Tests.h"
#include <utility>
#include <vector>

// Les attentes sont écrites à partir des motifs de référence, pas calculées par Jeu.
void verifier(bool condition, const char* description);
void rendreVivantes(Grille& grille, const std::vector<std::pair<int, int>>& positions);

void testerMotifsReference()
{
    Grille bloc(4, 4);
    rendreVivantes(bloc, {{1, 1}, {1, 2}, {2, 1}, {2, 2}});
    verifier(Tests::verifierGrille(bloc, bloc, 1), "bloc a t=1");
    verifier(Tests::verifierGrille(bloc, bloc, 100), "bloc a t=100");

    Grille horizontale(5, 5);
    Grille verticale(5, 5);
    rendreVivantes(horizontale, {{2, 1}, {2, 2}, {2, 3}});
    rendreVivantes(verticale, {{1, 2}, {2, 2}, {3, 2}});
    const int iterations[] = {1, 2, 5, 100};
    for (int iteration : iterations) {
        const Grille& attendue = iteration % 2 == 0 ? horizontale : verticale;
        verifier(Tests::verifierGrille(horizontale, attendue, iteration), "oscillateur a l'iteration demandee");
    }

    Grille planeur(5, 10);
    rendreVivantes(planeur, {{0, 2}, {1, 3}, {2, 1}, {2, 2}, {2, 3}});
    Grille translate(5, 10);
    rendreVivantes(translate, {{1, 3}, {2, 4}, {3, 2}, {3, 3}, {3, 4}});
    verifier(Tests::verifierGrille(planeur, translate, 4), "planeur translate d'une case a t=4");
    verifier(planeur.cellule(0, 2).estVivante() && !planeur.cellule(1, 2).estVivante(),
        "grille de reference preservee");
}
