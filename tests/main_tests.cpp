#include "Tests.h"
#include <exception>
#include <iostream>

// Le bloc est un point fixe : il doit rester identique, même après 100 générations.
bool testerBloc()
{
    Grille bloc(4, 4);
    for (int ligne = 1; ligne <= 2; ++ligne) {
        for (int colonne = 1; colonne <= 2; ++colonne) {
            bloc.definirEtat(ligne, colonne, true);
        }
    }
    return Tests::verifierGrille(bloc, bloc, 100);
}

// L'oscillateur horizontal devient vertical à chaque génération impaire.
// Ce cas vérifie notamment que les cellules sont calculées simultanément.
bool testerOscillateur()
{
    Grille initiale(5, 5);
    Grille attendue(5, 5);
    for (int position = 1; position <= 3; ++position) {
        initiale.definirEtat(2, position, true);
        attendue.definirEtat(position, 2, true);
    }
    return Tests::verifierGrille(initiale, attendue, 5);
}

// Le planeur du sujet doit se déplacer d'une ligne et d'une colonne en 4 générations.
// L'attente est écrite à la main, indépendamment de l'algorithme testé.
bool testerPlaneur()
{
    Grille initiale(5, 10);
    initiale.definirEtat(0, 2, true);
    initiale.definirEtat(1, 3, true);
    initiale.definirEtat(2, 1, true);
    initiale.definirEtat(2, 2, true);
    initiale.definirEtat(2, 3, true);

    Grille attendue(5, 10);
    attendue.definirEtat(1, 3, true);
    attendue.definirEtat(2, 4, true);
    attendue.definirEtat(3, 2, true);
    attendue.definirEtat(3, 3, true);
    attendue.definirEtat(3, 4, true);
    return Tests::verifierGrille(initiale, attendue, 4);
}

// Lance exactement trois tests. Un échec ou une exception donne un code non nul.
int main()
{
    try {
        const bool resultats[3] = {testerBloc(), testerOscillateur(), testerPlaneur()};
        const char* noms[3] = {"Bloc stable", "Oscillateur", "Planeur"};
        int nbEchecs = 0;
        for (int indice = 0; indice < 3; ++indice) {
            std::cout << noms[indice] << " : ";
            if (resultats[indice]) {
                std::cout << "OK\n";
            } else {
                std::cout << "ECHEC\n";
                ++nbEchecs;
            }
        }
        std::cout << "3 tests, " << nbEchecs << " echec(s).\n";
        if (nbEchecs > 0) {
            return 1;
        }
        return 0;
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur pendant les tests : " << erreur.what() << '\n';
        return 1;
    }
}
