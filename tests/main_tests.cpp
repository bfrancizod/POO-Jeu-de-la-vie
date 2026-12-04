#include "EtatVivant.h"
#include "EtatMort.h"
#include "Cellule.h"
#include "Grille.h"
#include "RegleConway.h"
#include "Jeu.h"
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

// Compteurs réservés aux tests, pour afficher un bilan réel des vérifications.
int nbVerifications = 0;
int nbEchecs = 0;

// Centralise le message d'erreur et poursuit les autres tests après un échec.
void verifier(bool condition, const char* description)
{
    ++nbVerifications;
    if (!condition) {
        ++nbEchecs;
        std::cerr << "Echec : " << description << '\n';
    }
}

// Vérifie le contrat des états directement, puis via leur interface commune.
void testerEtats()
{
    EtatVivant vivant;
    EtatMort mort;
    verifier(vivant.estVivante(), "etat vivant");
    verifier(!mort.estVivante(), "etat mort");
    const EtatCellule& baseVivante = vivant;
    const EtatCellule& baseMorte = mort;
    verifier(baseVivante.estVivante(), "appel virtuel vivant");
    verifier(!baseMorte.estVivante(), "appel virtuel mort");
}

// Vérifie les changements et l'indépendance des cellules copiées ou affectées.
void testerCellules()
{
    Cellule cellule;
    Cellule vivante(true);
    Cellule morte(false);
    verifier(!cellule.estVivante(), "cellule morte par defaut");
    verifier(vivante.estVivante(), "construction vivante");
    verifier(!morte.estVivante(), "construction morte");
    cellule.definirEtat(true);
    verifier(cellule.estVivante(), "mort vers vivant");
    Cellule copie = cellule;
    cellule.definirEtat(false);
    verifier(!cellule.estVivante() && copie.estVivante(), "copie vivante independante");
    cellule.definirEtat(true);
    verifier(cellule.estVivante(), "retour a l'etat vivant");
    copie.definirEtat(false);
    verifier(!copie.estVivante() && cellule.estVivante(), "original independant de sa copie");

    Cellule copieMorte = morte;
    morte.definirEtat(true);
    verifier(!copieMorte.estVivante() && morte.estVivante(), "copie morte independante");
    Cellule affectee;
    affectee = cellule;
    cellule.definirEtat(false);
    verifier(affectee.estVivante() && !cellule.estVivante(), "affectation independante");
    Cellule persistante;
    {
        Cellule locale(true);
        persistante = locale;
    } // locale est détruite ici ; les états partagés doivent rester valides.
    verifier(persistante.estVivante(), "etat valide apres destruction de la source");
}

// Vérifie la construction et le refus des dimensions invalides.
void testerConstructionGrille()
{
    bool constructionReussie = false;
    try {
        Grille rectangle(2, 5);
        Grille petite(1, 1);
        constructionReussie = true;
    } catch (const std::exception& erreur) {
        std::cerr << erreur.what() << '\n';
    }
    verifier(constructionReussie, "construction des grilles 2x5 et 1x1");

    // Chaque paire doit être rejetée avant de tenter une allocation.
    const int dimensionsInvalides[][2] = {{0, 5}, {2, 0}, {-1, 5}, {2, -1}, {1000000, 1000000}};
    for (const auto& dimensions : dimensionsInvalides) {
        bool rejetee = false;
        try {
            Grille grille(dimensions[0], dimensions[1]);
        } catch (const std::invalid_argument&) {
            rejetee = true;
        }
        verifier(rejetee, "dimensions invalides refusees");
    }
}

// Vérifie une grille rectangulaire, son état initial et les accès interdits.
void testerLectureGrille()
{
    const Grille grille(2, 5);
    verifier(grille.getLignes() == 2, "nombre de lignes");
    verifier(grille.getColonnes() == 5, "nombre de colonnes");
    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            verifier(!grille.cellule(ligne, colonne).estVivante(), "cellule initialement morte");
        }
    }
    const Cellule& premiere = grille.cellule(0, 0);
    const Cellule& seconde = grille.cellule(0, 0);
    verifier(&premiere == &seconde, "lecture sans copie de cellule");
    const Grille petite(1, 1);
    verifier(petite.getLignes() == 1 && petite.getColonnes() == 1
        && !petite.cellule(0, 0).estVivante(), "lecture d'une grille 1x1");

    const int positionsInvalides[][2] = {{-1, 0}, {0, -1}, {2, 0}, {0, 5}};
    for (const auto& position : positionsInvalides) {
        bool rejetee = false;
        try {
            grille.cellule(position[0], position[1]);
        } catch (const std::out_of_range&) {
            rejetee = true;
        }
        verifier(rejetee, "lecture hors limites refusee");
    }
}

// Vérifie qu'on modifie une seule cellule à la fois, y compris aux quatre coins.
void testerModificationGrille()
{
    Grille grille(2, 5);
    const Cellule& premiere = grille.cellule(0, 0);
    grille.definirEtat(0, 0, true);
    verifier(grille.cellule(0, 0).estVivante(), "cellule (0,0) devenue vivante");
    verifier(premiere.estVivante(), "la reference vers la cellule voit le changement");
    verifier(!grille.cellule(0, 1).estVivante() && !grille.cellule(1, 0).estVivante(),
        "les voisines ne changent pas");

    grille.definirEtat(0, 0, true);
    verifier(grille.cellule(0, 0).estVivante(), "rendre vivante une cellule deja vivante");
    grille.definirEtat(0, 0, false);
    verifier(!grille.cellule(0, 0).estVivante(), "cellule (0,0) redevenue morte");
    grille.definirEtat(0, 0, false);
    verifier(!grille.cellule(0, 0).estVivante(), "rendre morte une cellule deja morte");

    // Les quatre coins (ligne, colonne) de la grille 2x5.
    const int coins[][2] = {{0, 0}, {0, 4}, {1, 0}, {1, 4}};
    for (const auto& coin : coins) {
        grille.definirEtat(coin[0], coin[1], true);
    }
    int nbVivantes = 0;
    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            if (grille.cellule(ligne, colonne).estVivante()) {
                ++nbVivantes;
            }
        }
    }
    verifier(nbVivantes == 4, "seuls les quatre coins sont vivants");
}

// Vérifie que l'écriture hors limites est refusée et ne modifie jamais la grille.
void testerEcritureHorsLimites()
{
    Grille grille(2, 5);
    const int positionsInvalides[][2] = {{-1, 0}, {0, -1}, {2, 0}, {0, 5}, {-1, -1}, {2, 5}};
    for (const auto& position : positionsInvalides) {
        bool rejetee = false;
        try {
            grille.definirEtat(position[0], position[1], true);
        } catch (const std::out_of_range&) {
            rejetee = true;
        }
        verifier(rejetee, "ecriture hors limites refusee");
    }
    // Apres tous ces refus, la grille doit etre restee entierement morte.
    int nbVivantes = 0;
    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            if (grille.cellule(ligne, colonne).estVivante()) {
                ++nbVivantes;
            }
        }
    }
    verifier(nbVivantes == 0, "aucune cellule modifiee apres un refus");
    // Les cases valides les plus proches des bords restent utilisables.
    grille.definirEtat(1, 4, true);
    verifier(grille.cellule(1, 4).estVivante(), "derniere case valide modifiable");
}

// Rend vivantes les cases indiquées (ligne, colonne) pour préparer un test.
void rendreVivantes(Grille& grille, const std::vector<std::pair<int, int>>& positions)
{
    for (const auto& position : positions) {
        grille.definirEtat(position.first, position.second, true);
    }
}

// Vérifie le comptage au centre, sur les bords et dans les coins, puis les cas limites.
void testerComptageVoisines()
{
    // Grille 3x3 morte : aucune voisine vivante.
    Grille vide(3, 3);
    verifier(vide.compterVoisines(1, 1) == 0, "grille morte : 0 voisine");

    // Grille 3x3 entierement vivante : centre 8, bords 5, coins 3.
    Grille pleine(3, 3);
    for (int ligne = 0; ligne < 3; ++ligne) {
        for (int colonne = 0; colonne < 3; ++colonne) {
            pleine.definirEtat(ligne, colonne, true);
        }
    }
    verifier(pleine.compterVoisines(1, 1) == 8, "centre : 8 voisines");
    verifier(pleine.compterVoisines(0, 1) == 5, "bord haut : 5 voisines");
    verifier(pleine.compterVoisines(2, 1) == 5, "bord bas : 5 voisines");
    verifier(pleine.compterVoisines(1, 0) == 5, "bord gauche : 5 voisines");
    verifier(pleine.compterVoisines(1, 2) == 5, "bord droit : 5 voisines");
    verifier(pleine.compterVoisines(0, 0) == 3, "coin haut gauche : 3 voisines");
    verifier(pleine.compterVoisines(0, 2) == 3, "coin haut droit : 3 voisines");
    verifier(pleine.compterVoisines(2, 0) == 3, "coin bas gauche : 3 voisines");
    verifier(pleine.compterVoisines(2, 2) == 3, "coin bas droit : 3 voisines");

    // Une cellule ne se compte jamais elle-meme.
    Grille seule(3, 3);
    rendreVivantes(seule, {{1, 1}});
    verifier(seule.compterVoisines(1, 1) == 0, "une cellule ne se compte pas elle-meme");
    verifier(seule.compterVoisines(0, 0) == 1, "voisine en diagonale");
    verifier(seule.compterVoisines(0, 1) == 1, "voisine au-dessus");

    // Un motif precis : seules les cases vivantes autour de la cellule comptent.
    Grille motif(3, 3);
    rendreVivantes(motif, {{0, 0}, {0, 2}, {1, 1}, {2, 1}});
    verifier(motif.compterVoisines(1, 1) == 3, "motif : centre");
    verifier(motif.compterVoisines(0, 1) == 3, "motif : bord haut");
    verifier(motif.compterVoisines(2, 2) == 2, "motif : coin bas droit");

    // Les bords ne se rejoignent pas : pas de grille torique.
    Grille ligneUnique(1, 3);
    rendreVivantes(ligneUnique, {{0, 2}});
    verifier(ligneUnique.compterVoisines(0, 0) == 0, "colonnes opposees non voisines");
    verifier(ligneUnique.compterVoisines(0, 1) == 1, "voisine de droite");
    Grille carre(3, 3);
    rendreVivantes(carre, {{2, 2}});
    verifier(carre.compterVoisines(0, 0) == 0, "coins opposes non voisins");
    Grille minuscule(1, 1);
    rendreVivantes(minuscule, {{0, 0}});
    verifier(minuscule.compterVoisines(0, 0) == 0, "grille 1x1 : aucune voisine");

    // Rectangle 2x5 : verifie qu'on ne confond pas lignes et colonnes.
    Grille rectangle(2, 5);
    rendreVivantes(rectangle, {{1, 4}});
    verifier(rectangle.compterVoisines(0, 3) == 1, "rectangle : diagonale");
    verifier(rectangle.compterVoisines(0, 4) == 1, "rectangle : au-dessus");
    verifier(rectangle.compterVoisines(1, 3) == 1, "rectangle : a gauche");
    verifier(rectangle.compterVoisines(0, 0) == 0, "rectangle : case eloignee");

    // Coordonnees invalides : refusees, comme pour la lecture et l'ecriture.
    const int positionsInvalides[][2] = {{-1, 0}, {0, -1}, {3, 0}, {0, 3}};
    for (const auto& position : positionsInvalides) {
        bool rejetee = false;
        try {
            vide.compterVoisines(position[0], position[1]);
        } catch (const std::out_of_range&) {
            rejetee = true;
        }
        verifier(rejetee, "comptage hors limites refuse");
    }
}

// Vérifie la comparaison : identité, différences d'une cellule et dimensions différentes.
void testerComparaisonGrilles()
{
    // Deux grilles mortes de memes dimensions sont identiques.
    Grille a(2, 5);
    Grille b(2, 5);
    verifier(a.identique(b), "deux grilles mortes identiques");
    verifier(a.identique(a), "une grille est identique a elle-meme");

    // Memes cellules vivantes aux memes places : identiques, dans les deux sens.
    rendreVivantes(a, {{0, 1}, {1, 4}});
    rendreVivantes(b, {{1, 4}, {0, 1}});
    verifier(a.identique(b) && b.identique(a), "memes cellules vivantes : identiques");

    // Une seule cellule differente suffit pour que les grilles different.
    b.definirEtat(1, 4, false);
    verifier(!a.identique(b) && !b.identique(a), "une cellule vivante en moins");
    b.definirEtat(1, 4, true);
    b.definirEtat(0, 0, true);
    verifier(!a.identique(b) && !b.identique(a), "une cellule vivante en plus");
    b.definirEtat(0, 0, false);
    verifier(a.identique(b), "grilles redevenues identiques");

    // Autant de cellules vivantes, mais a des places differentes.
    Grille c(2, 5);
    rendreVivantes(c, {{0, 1}, {1, 3}});
    verifier(!a.identique(c), "memes effectifs, places differentes");

    // Dimensions differentes : jamais identiques, meme avec autant de cases (2x5 et 5x2).
    Grille couchee(2, 5);
    Grille debout(5, 2);
    verifier(!couchee.identique(debout) && !debout.identique(couchee), "2x5 et 5x2 differentes");
    verifier(!couchee.identique(Grille(2, 4)), "2x5 et 2x4 differentes");

    // Comparer ne modifie aucune des deux grilles.
    verifier(a.cellule(0, 1).estVivante() && a.cellule(1, 4).estVivante()
        && !a.cellule(0, 0).estVivante(), "comparaison sans effet sur la grille");
}

// Vérifie les neuf voisinages possibles pour une cellule vivante puis morte.
void testerRegleConway()
{
    RegleConway regle;
    const Regle& base = regle; // Même objet, interrogé via son interface abstraite.
    // Résultats écrits à partir de l'énoncé, indépendamment du code testé.
    // Chaque indice représente un nombre de voisines de 0 à 8.
    const bool survieAttendue[9] = {false, false, true, true, false, false, false, false, false};
    const bool naissanceAttendue[9] = {false, false, false, true, false, false, false, false, false};
    for (int nbVoisines = 0; nbVoisines <= 8; ++nbVoisines) {
        verifier(regle.calculer(true, nbVoisines) == survieAttendue[nbVoisines],
            "survie ou mort d'une cellule vivante");
        verifier(regle.calculer(false, nbVoisines) == naissanceAttendue[nbVoisines],
            "naissance ou maintien d'une cellule morte");
        verifier(base.calculer(true, nbVoisines) == survieAttendue[nbVoisines],
            "survie ou mort via Regle");
        verifier(base.calculer(false, nbVoisines) == naissanceAttendue[nbVoisines],
            "naissance ou maintien via Regle");
    }
}

// Vérifie l'état initial, la propriété de la règle et le refus des paramètres invalides.
void testerInitialisationJeu()
{
    Grille initiale(2, 5);
    initiale.definirEtat(1, 4, true);
    auto regle = std::make_unique<RegleConway>();
    const Jeu jeu(initiale, std::move(regle), 10);
    verifier(!regle, "la regle a ete transferee au jeu");
    verifier(jeu.getIteration() == 0, "compteur initial a zero");
    verifier(jeu.getGrille().identique(initiale), "grille initiale conservee");
    initiale.definirEtat(1, 4, false);
    verifier(jeu.getGrille().cellule(1, 4).estVivante(), "jeu independant de la grille fournie");
    const Grille& premiere = jeu.getGrille();
    const Grille& seconde = jeu.getGrille();
    verifier(&premiere == &seconde, "lecture de la grille du jeu sans copie");

    const Jeu zero(initiale, std::make_unique<RegleConway>(), 0);
    verifier(zero.getIteration() == 0 && zero.getGrille().identique(initiale), "limite zero acceptee");
    bool regleRefusee = false;
    try {
        Jeu invalide(initiale, nullptr, 10);
    } catch (const std::invalid_argument&) {
        regleRefusee = true;
    }
    verifier(regleRefusee, "regle nulle refusee");
    bool limiteRefusee = false;
    try {
        Jeu invalide(initiale, std::make_unique<RegleConway>(), -1);
    } catch (const std::invalid_argument&) {
        limiteRefusee = true;
    }
    verifier(limiteRefusee, "limite negative refusee");
}

// Les résultats attendus sont construits indépendamment du moteur testé.
void testerGenerationsJeu()
{
    Grille horizontale(5, 5);
    Grille verticale(5, 5);
    for (int indice = 1; indice <= 3; ++indice) {
        horizontale.definirEtat(2, indice, true);
        verticale.definirEtat(indice, 2, true);
    }
    Jeu jeu(horizontale, std::make_unique<RegleConway>(), 5);
    for (int iteration = 1; iteration <= 5; ++iteration) {
        jeu.avancer();
        const Grille& attendue = iteration % 2 == 0 ? horizontale : verticale;
        verifier(jeu.getGrille().identique(attendue), "oscillateur : generation simultanee correcte");
        verifier(jeu.getIteration() == iteration && !jeu.estStable(), "compteur exact et oscillateur non stable");
    }
    verifier(jeu.estTermine(), "arret a la limite cinq");
    jeu.avancer();
    verifier(jeu.getIteration() == 5 && jeu.getGrille().identique(verticale), "aucun calcul apres la limite");
    verifier(horizontale.cellule(2, 1).estVivante() && !horizontale.cellule(1, 2).estVivante(), "grille fournie inchangee");

    Jeu zero(horizontale, std::make_unique<RegleConway>(), 0);
    zero.avancer();
    verifier(zero.estTermine() && zero.getIteration() == 0 && zero.getGrille().identique(horizontale), "limite zero sans transition");
    Jeu un(horizontale, std::make_unique<RegleConway>(), 1);
    un.avancer(); un.avancer();
    verifier(un.estTermine() && un.getIteration() == 1 && un.getGrille().identique(verticale), "limite un sans depassement");
}

void testerStabilisationJeu()
{
    Grille bloc(4, 4);
    rendreVivantes(bloc, {{1, 1}, {1, 2}, {2, 1}, {2, 2}});
    Jeu jeu(bloc, std::make_unique<RegleConway>(), 100);
    jeu.avancer();
    verifier(jeu.estStable() && jeu.estTermine() && jeu.getIteration() == 1
        && jeu.getGrille().identique(bloc), "bloc stable apres une transition");
    jeu.avancer();
    verifier(jeu.getIteration() == 1 && jeu.getGrille().identique(bloc), "aucun calcul apres stabilisation");
    Jeu vide(Grille(1, 1), std::make_unique<RegleConway>(), 10);
    vide.avancer();
    verifier(vide.estStable() && vide.getIteration() == 1, "grille vide stable");
    for (int position = 0; position <= 1; ++position) {
        Grille isolee(3, 3);
        isolee.definirEtat(position, position, true);
        Jeu cellule(isolee, std::make_unique<RegleConway>(), 10);
        cellule.avancer();
        verifier(!cellule.estStable() && cellule.getGrille().identique(Grille(3, 3)), "cellule isolee morte a t=1");
        cellule.avancer();
        verifier(cellule.estStable() && cellule.getIteration() == 2, "vide stabilise a t=2");
    }
}

// Une autre stratégie permet de vérifier que Jeu appelle bien sa règle injectée.
class RegleToutMort : public Regle {
public:
    bool calculer(bool, int) const override { return false; }
};

void testerRegleInjectee()
{
    Grille initiale(3, 3);
    rendreVivantes(initiale, {{1, 0}, {1, 1}, {1, 2}});
    Jeu jeu(initiale, std::make_unique<RegleToutMort>(), 1);
    jeu.avancer();
    verifier(jeu.getGrille().identique(Grille(3, 3)), "regle injectee effectivement utilisee");
}

// Tests de fichiers et des interfaces, regroupés dans un fichier séparé.
void testerFichiersIntegres();
void testerModeExecutionIntegre();
void testerVerificateurParametrable();
void testerMotifsReference();
void testerBonus();

// Le statut reste non nul dès qu'au moins une vérification échoue.
int main()
{
    testerEtats();
    testerCellules();
    testerConstructionGrille();
    testerLectureGrille();
    testerModificationGrille();
    testerEcritureHorsLimites();
    testerComptageVoisines();
    testerComparaisonGrilles();
    testerRegleConway();
    testerInitialisationJeu();
    testerGenerationsJeu();
    testerStabilisationJeu();
    testerRegleInjectee();
    testerFichiersIntegres();
    testerModeExecutionIntegre();
    testerVerificateurParametrable();
    testerMotifsReference();
    testerBonus();
    std::cout << nbVerifications << " verifications, " << nbEchecs << " echec(s).\n";
    if (nbEchecs > 0) {
        return 1;
    }
    return 0;
}
