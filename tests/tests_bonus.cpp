#include "Jeu.h"
#include "RegleConway.h"
#include <memory>
#include <limits>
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

// Les résultats sont écrits manuellement ; on vérifie aussi l'absence de pose partielle.
void testerPlacement()
{
    const std::vector<std::pair<int, int>> bloc = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    const std::vector<std::pair<int, int>> oscillateur = {{0, 0}, {0, 1}, {0, 2}};
    const std::vector<std::pair<int, int>> planeur = {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}};
    Jeu jeu(Grille(8, 8), std::make_unique<RegleConway>(), 10);
    verifier(jeu.placerMotif(0, 0, bloc), "pose du bloc acceptee");
    Grille attendue(8, 8);
    rendreVivantes(attendue, {{0, 0}, {0, 1}, {1, 0}, {1, 1}});
    verifier(jeu.getGrille().identique(attendue) && jeu.getIteration() == 0, "bloc pose exactement sans generation");
    jeu.avancer();
    verifier(jeu.estStable(), "bloc pose devient stable");
    verifier(jeu.placerMotif(5, 3, oscillateur), "pose apres stabilite acceptee");
    verifier(!jeu.estTermine() && jeu.getIteration() == 1, "reprise sans remise a zero du compteur");
    jeu.avancer();
    rendreVivantes(attendue, {{4, 4}, {5, 4}, {6, 4}});
    verifier(jeu.getGrille().identique(attendue), "oscillateur evolue et bloc initial conserve");

    Jeu glisseur(Grille(7, 7), std::make_unique<RegleConway>(), 5);
    verifier(glisseur.placerMotif(1, 1, planeur), "pose du planeur acceptee");
    Grille planeurAttendu(7, 7);
    rendreVivantes(planeurAttendu, {{1, 2}, {2, 3}, {3, 1}, {3, 2}, {3, 3}});
    verifier(glisseur.getGrille().identique(planeurAttendu), "planeur pose exactement");
    for (int indice = 0; indice < 4; ++indice) glisseur.avancer();
    Grille translate(7, 7);
    rendreVivantes(translate, {{2, 3}, {3, 4}, {4, 2}, {4, 3}, {4, 4}});
    verifier(glisseur.getGrille().identique(translate), "planeur pose puis translate a t=4");

    Grille vide(4, 4, true);
    vide.definirObstacle(1, 1, true);
    Jeu refuse(vide, std::make_unique<RegleConway>(), 10);
    verifier(!refuse.placerMotif(0, 0, bloc) && refuse.getGrille().identique(vide), "obstacle mort intact et pose atomique");
    verifier(!refuse.placerMotif(3, 3, bloc) && refuse.getGrille().identique(vide), "debordement refuse aussi en torique");
    verifier(!refuse.placerMotif(-1, 0, bloc), "ancre negative refusee");
    verifier(!refuse.placerMotif(4, 0, bloc), "ancre hors grille refusee");
    verifier(!refuse.placerMotif(0, 0, {}), "motif vide refuse");
    verifier(!refuse.placerMotif(0, 0, {{0, 0}, {-1, 0}}), "decalage negatif refuse sans pose partielle");
    verifier(!refuse.placerMotif(0, 0, {{0, 0}, {0, std::numeric_limits<int>::max()}}), "grand decalage refuse sans debordement entier");
    verifier(refuse.getGrille().identique(vide), "tous les refus preservent la grille");
    refuse.avancer();
    verifier(refuse.estStable(), "grille vide stable avant refus");
    verifier(!refuse.placerMotif(0, 0, bloc) && refuse.estStable(), "refus preserve aussi la stabilite");
    verifier(refuse.placerMotif(2, 2, bloc), "pose contre le bord acceptee quand elle tient");
    verifier(refuse.getGrille().estTorique() && refuse.getGrille().cellule(1, 1).estObstacle(), "pose preserve torique et masque");

    Grille vivant(3, 3);
    vivant.definirEtat(1, 1, true);
    vivant.definirObstacle(1, 1, true);
    Jeu obstacleVivant(vivant, std::make_unique<RegleConway>(), 2);
    verifier(!obstacleVivant.placerMotif(0, 0, bloc)
        && obstacleVivant.getGrille().identique(vivant), "obstacle vivant refuse aussi le motif");
    Jeu limite(Grille(4, 4), std::make_unique<RegleConway>(), 1);
    limite.avancer();
    Grille avant = limite.getGrille();
    verifier(!limite.placerMotif(0, 0, bloc) && limite.getGrille().identique(avant)
        && limite.getIteration() == 1, "aucune pose apres la limite");
    Jeu zero(Grille(4, 4), std::make_unique<RegleConway>(), 0);
    verifier(!zero.placerMotif(0, 0, bloc), "limite zero refuse toute mutation");
}

void testerBonus()
{
    testerTorique();
    testerObstacles();
    testerPlacement();
}
