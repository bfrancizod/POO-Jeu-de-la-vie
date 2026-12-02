#include "EtatVivant.h"
#include "EtatMort.h"
#include "Cellule.h"
#include "Grille.h"
#include <iostream>
#include <stdexcept>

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

// Le statut reste non nul dès qu'au moins une vérification échoue.
int main()
{
    testerEtats();
    testerCellules();
    testerConstructionGrille();
    testerLectureGrille();
    testerModificationGrille();
    testerEcritureHorsLimites();
    std::cout << nbVerifications << " verifications, " << nbEchecs << " echec(s).\n";
    if (nbEchecs > 0) {
        return 1;
    }
    return 0;
}
