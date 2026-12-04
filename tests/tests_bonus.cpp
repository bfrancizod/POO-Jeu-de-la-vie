#include "Jeu.h"
#include "RegleConway.h"
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

void verifier(bool condition, const char* description);
void rendreVivantes(Grille& grille, const std::vector<std::pair<int, int>>& positions);

// Attentes choisies à la main pour vérifier les raccordements et les doublons.
void testerTorique()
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

// Les obstacles restent fixes, mais continuent de participer au voisinage.
void testerObstacles()
{
    Cellule cellule(true);
    cellule.definirObstacle(true);
    cellule.definirEtat(false);
    verifier(cellule.estVivante() && cellule.estObstacle(), "obstacle vivant bloque le changement");
    Cellule copie = cellule;
    copie.definirObstacle(false);
    copie.definirEtat(false);
    verifier(cellule.estObstacle() && !copie.estVivante(), "copie d'obstacle independante");

    Grille initiale(5, 5);
    rendreVivantes(initiale, {{1, 1}, {1, 2}, {2, 1}});
    initiale.definirObstacle(2, 2, true);
    verifier(initiale.compterVoisines(2, 2) == 3, "obstacle mort entoure de trois vivantes");
    Jeu jeu(initiale, std::make_unique<RegleConway>(), 3);
    jeu.avancer();
    verifier(!jeu.getGrille().cellule(2, 2).estVivante(), "obstacle mort ne nait pas");
    verifier(jeu.getGrille().cellule(1, 1).estVivante(), "cellule libre evolue normalement");
    verifier(jeu.getGrille().cellule(2, 2).estObstacle(), "masque conserve dans la generation suivante");
    jeu.avancer();
    verifier(jeu.getGrille().cellule(2, 2).estObstacle(), "masque conserve a long terme");

    Grille isolee(3, 3, true);
    isolee.definirEtat(0, 0, true);
    isolee.definirObstacle(0, 0, true);
    verifier(isolee.compterVoisines(2, 2) == 1, "obstacle vivant compte aussi au bord torique");
    Jeu isole(isolee, std::make_unique<RegleConway>(), 5);
    isole.avancer();
    verifier(isole.getGrille().identique(isolee) && isole.estStable(), "obstacle vivant isole survit");
    Grille sansMasque = isolee;
    sansMasque.definirObstacle(0, 0, false);
    verifier(!sansMasque.identique(isolee), "comparaison inclut les obstacles");

    Grille naissance(3, 3);
    rendreVivantes(naissance, {{0, 0}, {0, 1}, {1, 0}});
    naissance.definirObstacle(0, 0, true);
    Jeu voisinage(naissance, std::make_unique<RegleConway>(), 1);
    voisinage.avancer();
    verifier(voisinage.getGrille().cellule(1, 1).estVivante(), "obstacle vivant contribue a une naissance");

    Grille masque(3, 3);
    masque.definirEtat(1, 1, true);
    sansMasque.appliquerObstacles(masque);
    verifier(sansMasque.cellule(1, 1).estObstacle() && !sansMasque.cellule(0, 0).estObstacle(),
        "application du masque sans changer les etats");
    Grille avant = sansMasque;
    bool refuse = false;
    try { sansMasque.appliquerObstacles(Grille(2, 3)); }
    catch (const std::invalid_argument&) { refuse = true; }
    verifier(refuse && sansMasque.identique(avant), "dimensions du masque refusees sans modification");
    refuse = false;
    try { sansMasque.definirObstacle(-1, 0, true); }
    catch (const std::out_of_range&) { refuse = true; }
    verifier(refuse && sansMasque.identique(avant), "obstacle hors limites refuse");
}

void testerBonus()
{
    testerTorique();
    testerObstacles();
}
