#include "EtatVivant.h"
#include "EtatMort.h"
#include "Cellule.h"
#include "Grille.h"
#include "GestionFichier.h"
#include "ModeExecution.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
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

// Écrit un petit fichier texte pour un test ; chaque test le supprime ensuite.
void ecrireFichier(const std::string& nom, const std::string& contenu)
{
    std::ofstream sortie(nom);
    sortie << contenu;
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

// Vrai si lireDimensions refuse le fichier (runtime_error) sans modifier les sorties.
bool dimensionsRefusees(const std::string& nom)
{
    int lignes = -7;
    int colonnes = -8;
    try {
        GestionFichier::lireDimensions(nom, lignes, colonnes);
    } catch (const std::runtime_error&) {
        return lignes == -7 && colonnes == -8;
    }
    return false;
}

// Vérifie la lecture de la première ligne : cas normaux et fichiers incorrects.
void testerLectureDimensions()
{
    const std::string nom = "tmp_test_dimensions.txt";
    int lignes = 0;
    int colonnes = 0;

    // Cas normal : seule la première ligne est lue, le reste du fichier est ignoré.
    ecrireFichier(nom, "5 10\n0 0 1\n");
    GestionFichier::lireDimensions(nom, lignes, colonnes);
    verifier(lignes == 5 && colonnes == 10, "dimensions 5 x 10 lues");

    // Un fichier qui ne contient que la première ligne, sans retour à la ligne final.
    ecrireFichier(nom, "3 4");
    GestionFichier::lireDimensions(nom, lignes, colonnes);
    verifier(lignes == 3 && colonnes == 4, "dimensions sans retour a la ligne final");

    // Fichier créé sous Windows (fin de ligne \r\n) avec des espaces en trop.
    ecrireFichier(nom, "  2   7  \r\n");
    GestionFichier::lireDimensions(nom, lignes, colonnes);
    verifier(lignes == 2 && colonnes == 7, "fin de ligne Windows et espaces acceptes");

    // Premières lignes incorrectes : refusées, et les sorties restent inchangées.
    const char* contenusInvalides[] = {
        "", "\n", "5\n", "5 abc\n", "abc 5\n", "-3 4\n", "3 -4\n", "0 4\n", "4 0\n",
        "3 4 5\n", "3,4\n", "3.5 4\n", "99999999999 4\n"};
    for (const char* contenu : contenusInvalides) {
        ecrireFichier(nom, contenu);
        verifier(dimensionsRefusees(nom), "premiere ligne invalide refusee, sorties inchangees");
    }

    // Fichier introuvable.
    std::filesystem::remove(nom);
    verifier(dimensionsRefusees(nom), "fichier introuvable refuse");
}

// Vrai si charger refuse le fichier en levant une runtime_error.
bool chargementRefuse(const std::string& nom)
{
    try {
        GestionFichier::charger(nom);
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

// Vérifie le chargement d'une grille complète et le refus des fichiers incorrects.
void testerChargementGrille()
{
    const std::string nom = "tmp_test_chargement.txt";

    // Un planeur de 5 lignes sur 10 colonnes, au format de l'énoncé.
    ecrireFichier(nom,
        "5 10\n"
        "0 0 1 0 0 0 0 0 0 0\n"
        "0 0 0 1 0 0 0 0 0 0\n"
        "0 1 1 1 0 0 0 0 0 0\n"
        "0 0 0 0 0 0 0 0 0 0\n"
        "0 0 0 0 0 0 0 0 0 0\n");
    const Grille chargee = GestionFichier::charger(nom);
    verifier(chargee.getLignes() == 5 && chargee.getColonnes() == 10, "dimensions de la grille chargee");
    Grille attendue(5, 10);
    rendreVivantes(attendue, {{0, 2}, {1, 3}, {2, 1}, {2, 2}, {2, 3}});
    verifier(chargee.identique(attendue), "cellules vivantes aux bonnes places");
    verifier(chargee.compterVoisines(1, 2) == 5, "la grille chargee est utilisable");

    // Espaces multiples, lignes vides et fins de ligne Windows sont acceptés.
    ecrireFichier(nom, "2 2\r\n1  0\r\n\r\n0 1\r\n");
    Grille diagonale(2, 2);
    rendreVivantes(diagonale, {{0, 0}, {1, 1}});
    verifier(GestionFichier::charger(nom).identique(diagonale), "espaces et fins de ligne Windows");

    // Une grille toute morte est valide.
    ecrireFichier(nom, "1 3\n0 0 0\n");
    verifier(GestionFichier::charger(nom).identique(Grille(1, 3)), "grille morte chargee");

    // Matrices incorrectes : matrice absente, incomplete, trop grande, valeurs interdites.
    const char* matricesInvalides[] = {
        "2 3\n",
        "2 3\n1 0 1\n0 1\n",
        "2 3\n1 0 1\n0 1 0 1\n",
        "2 3\n1 0 2\n0 1 0\n",
        "2 3\n1 0 x\n0 1 0\n",
        "2 3\n101\n010\n",
        "2 3\n1 0 -1\n0 1 0\n",
        "2 3\n1 0 1.0\n0 1 0\n",
        "2 3\n1 0 01\n0 1 0\n",
        "0 3\n1 0 1\n"};
    for (const char* contenu : matricesInvalides) {
        ecrireFichier(nom, contenu);
        verifier(chargementRefuse(nom), "matrice invalide refusee");
    }

    // Grille trop grande : refusee par Grille avant de lire la matrice.
    ecrireFichier(nom, "2000 2000\n");
    bool tropGrande = false;
    try {
        GestionFichier::charger(nom);
    } catch (const std::invalid_argument&) {
        tropGrande = true;
    }
    verifier(tropGrande, "grille trop grande refusee");

    // Fichier introuvable.
    std::filesystem::remove(nom);
    verifier(chargementRefuse(nom), "fichier introuvable refuse");
}

// Vrai si nomDossierSortie refuse le chemin (invalid_argument).
bool nomDossierRefuse(const std::string& chemin)
{
    try {
        GestionFichier::nomDossierSortie(chemin);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

// Vérifie le nom et la création du dossier de sortie.
void testerDossierSortie()
{
    // Le nom du fichier sans extension, suivi de _out, à côté du fichier d'entrée.
    verifier(GestionFichier::nomDossierSortie("grilles/planeur.txt") == "grilles/planeur_out",
        "dossier de sortie avec sous-dossier");
    verifier(GestionFichier::nomDossierSortie("planeur.txt") == "planeur_out", "dossier de sortie simple");
    verifier(GestionFichier::nomDossierSortie("planeur") == "planeur_out", "fichier sans extension");
    verifier(GestionFichier::nomDossierSortie("archive.tar.gz") == "archive.tar_out",
        "seule la derniere extension est retiree");
    verifier(GestionFichier::nomDossierSortie("a.b/planeur") == "a.b/planeur_out",
        "un point dans un nom de dossier n'est pas une extension");
    verifier(GestionFichier::nomDossierSortie(".cache") == ".cache_out",
        "un nom qui commence par un point n'a pas d'extension");
    verifier(nomDossierRefuse(""), "chemin vide refuse");
    verifier(nomDossierRefuse("grilles/"), "chemin sans nom de fichier refuse");

    // Création : le dossier apparaît, et un deuxième appel ne pose pas de problème.
    const std::string entree = "tmp_test_sortie.txt";
    const std::string dossier = "tmp_test_sortie_out";
    std::filesystem::remove_all(dossier);
    verifier(GestionFichier::creerDossierSortie(entree) == dossier, "creerDossierSortie renvoie le nom");
    verifier(std::filesystem::is_directory(dossier), "le dossier de sortie existe");
    verifier(GestionFichier::creerDossierSortie(entree) == dossier, "deuxieme creation sans erreur");
    verifier(std::filesystem::is_directory(dossier), "le dossier existe toujours");
    std::filesystem::remove_all(dossier);

    // Un fichier ordinaire qui porte déjà le nom du dossier bloque la création.
    ecrireFichier(dossier, "je suis un fichier");
    bool bloque = false;
    try {
        GestionFichier::creerDossierSortie(entree);
    } catch (const std::runtime_error&) {
        bloque = true;
    }
    verifier(bloque, "creation impossible si un fichier porte le nom");
    std::filesystem::remove_all(dossier);
}

// Vérifie l'écriture d'une génération : nom du fichier, contenu exact et relecture.
void testerSauvegardeGeneration()
{
    const std::string dossier = "tmp_test_generations";
    std::filesystem::remove_all(dossier);
    std::filesystem::create_directories(dossier);

    Grille grille(2, 3);
    rendreVivantes(grille, {{0, 0}, {0, 2}, {1, 1}});

    // Nom du fichier : numero sur quatre chiffres.
    const std::string chemin = GestionFichier::sauvegarder(grille, dossier, 7);
    verifier(chemin == dossier + "/generation_0007.txt", "nom du fichier de la generation");
    verifier(std::filesystem::is_regular_file(chemin), "le fichier de la generation existe");

    // Contenu exact, identique au format d'entrée : on relit le fichier ligne par ligne.
    std::ifstream lecture(chemin);
    std::string contenu;
    std::string ligne;
    while (std::getline(lecture, ligne)) {
        contenu += ligne + "\n";
    }
    verifier(contenu == "2 3\n1 0 1\n0 1 0\n", "contenu au format d'entree");

    // Aller-retour : ce qu'on écrit se recharge à l'identique.
    verifier(GestionFichier::charger(chemin).identique(grille), "ecriture puis chargement identiques");

    // Plusieurs générations donnent plusieurs fichiers distincts.
    const std::string zero = GestionFichier::sauvegarder(grille, dossier, 0);
    const std::string douze = GestionFichier::sauvegarder(grille, dossier, 12);
    verifier(zero == dossier + "/generation_0000.txt" && douze == dossier + "/generation_0012.txt",
        "numeros zero et douze");

    // Grille d'une seule case.
    const Grille seule(1, 1);
    verifier(GestionFichier::charger(GestionFichier::sauvegarder(seule, dossier, 1)).identique(seule),
        "grille 1 x 1 sauvegardee");

    // Erreur : numéro négatif.
    bool negatifRefuse = false;
    try {
        GestionFichier::sauvegarder(grille, dossier, -1);
    } catch (const std::invalid_argument&) {
        negatifRefuse = true;
    }
    verifier(negatifRefuse, "numero negatif refuse");

    // Erreur : dossier inexistant.
    bool dossierRefuse = false;
    try {
        GestionFichier::sauvegarder(grille, "tmp_test_absent", 0);
    } catch (const std::runtime_error&) {
        dossierRefuse = true;
    }
    verifier(dossierRefuse, "dossier inexistant refuse");
    std::filesystem::remove_all(dossier);
}

// Faux mode pour les tests : il redéfinit les deux fonctions virtuelles pures
// et compte ses appels, ce qui prouve que l'appel passe bien par la classe mère.
int nbModesDetruits = 0;

class ModeDeTest : public ModeExecution {
public:
    int evenementsTraites = 0;
    explicit ModeDeTest(int delaiMs = 0) : ModeExecution(delaiMs) {}
    ~ModeDeTest() override { ++nbModesDetruits; }
    void executer(Jeu&) override {}
    void traiterEvenements() override { ++evenementsTraites; }
};

// Vérifie le délai commun, le polymorphisme et le destructeur virtuel de ModeExecution.
void testerModeExecution()
{
    // Délai par défaut, réglage et refus des valeurs négatives.
    ModeDeTest mode;
    verifier(mode.getDelaiMs() == 0, "delai nul par defaut");
    mode.definirDelaiMs(40);
    verifier(mode.getDelaiMs() == 40, "delai modifie");
    bool negatifRefuse = false;
    try {
        mode.definirDelaiMs(-1);
    } catch (const std::invalid_argument&) {
        negatifRefuse = true;
    }
    verifier(negatifRefuse, "delai negatif refuse");
    verifier(mode.getDelaiMs() == 40, "delai inchange apres un refus");
    verifier(ModeDeTest(250).getDelaiMs() == 250, "delai donne au constructeur");
    bool constructeurRefuse = false;
    try {
        ModeDeTest mauvais(-5);
    } catch (const std::invalid_argument&) {
        constructeurRefuse = true;
    }
    verifier(constructeurRefuse, "constructeur : delai negatif refuse");

    // attendre() fait réellement une pause au moins égale au délai.
    const auto debut = std::chrono::steady_clock::now();
    mode.attendre();
    const auto duree = std::chrono::steady_clock::now() - debut;
    verifier(duree >= std::chrono::milliseconds(40), "attendre() patiente le delai regle");

    // Polymorphisme : l'appel via ModeExecution* exécute la version de la classe fille.
    ModeExecution* pointeur = &mode;
    pointeur->traiterEvenements();
    pointeur->traiterEvenements();
    verifier(mode.evenementsTraites == 2, "traiterEvenements appelle la version du mode");

    // Destructeur virtuel : delete via la classe mère détruit bien l'objet fils.
    nbModesDetruits = 0;
    ModeExecution* alloue = new ModeDeTest(10);
    delete alloue;
    verifier(nbModesDetruits == 1, "destructeur de la classe fille appele");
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
    testerComptageVoisines();
    testerComparaisonGrilles();
    testerLectureDimensions();
    testerChargementGrille();
    testerDossierSortie();
    testerSauvegardeGeneration();
    testerModeExecution();
    std::cout << nbVerifications << " verifications, " << nbEchecs << " echec(s).\n";
    if (nbEchecs > 0) {
        return 1;
    }
    return 0;
}
