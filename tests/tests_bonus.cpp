#include "Jeu.h"
#include "RegleConway.h"
#include <memory>
#include <utility>
#include <vector>

void verifier(bool condition, const char* description);
void rendreVivantes(Grille& grille, const std::vector<std::pair<int, int>>& positions);

// Attentes choisies à la main pour vérifier les raccordements et les doublons.
void testerBonus()
{
    Grille classique(5, 5);
    rendreVivantes(classique, {{0, 4}, {4, 0}, {4, 4}});
    Grille torique = classique;
    torique.definirTorique(true);
    verifier(classique.compterVoisines(0, 0) == 0, "coin classique sans raccordement");
    verifier(torique.compterVoisines(0, 0) == 3, "coin torique avec trois voisines");
    verifier(!classique.identique(torique), "comparaison tient compte du mode torique");
    Jeu jeu(torique, std::make_unique<RegleConway>(), 2);
    jeu.avancer();
    Grille attendue(5, 5, true);
    rendreVivantes(attendue, {{0, 0}, {0, 4}, {4, 0}, {4, 4}});
    verifier(jeu.getGrille().identique(attendue), "bloc torique forme autour des quatre coins");
    jeu.avancer();
    verifier(jeu.estStable() && jeu.getIteration() == 2, "bloc torique stable au second calcul");
    verifier(jeu.getGrille().estTorique(), "mode torique conserve apres plusieurs generations");

    Grille seule(1, 1, true);
    seule.definirEtat(0, 0, true);
    verifier(seule.compterVoisines(0, 0) == 0, "torique 1x1 sans auto-voisinage");
    Grille paire(1, 2, true);
    rendreVivantes(paire, {{0, 0}, {0, 1}});
    verifier(paire.compterVoisines(0, 0) == 1, "torique 1x2 sans doublons");
    Grille colonne(2, 1, true);
    rendreVivantes(colonne, {{0, 0}, {1, 0}});
    verifier(colonne.compterVoisines(1, 0) == 1, "torique 2x1 sans doublons");
    Grille carre(2, 2, true);
    rendreVivantes(carre, {{0, 0}, {0, 1}, {1, 0}, {1, 1}});
    verifier(carre.compterVoisines(0, 0) == 3, "torique 2x2 trois voisines distinctes");

    Grille centre(7, 7);
    rendreVivantes(centre, {{3, 2}, {3, 3}, {3, 4}});
    Grille centreTorique = centre;
    centreTorique.definirTorique(true);
    Jeu normal(centre, std::make_unique<RegleConway>(), 2);
    Jeu raccorde(centreTorique, std::make_unique<RegleConway>(), 2);
    normal.avancer();
    raccorde.avancer();
    Grille resultat = raccorde.getGrille();
    resultat.definirTorique(false);
    verifier(resultat.identique(normal.getGrille()), "memes etats loin des bords");
}
