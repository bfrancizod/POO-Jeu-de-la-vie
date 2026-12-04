#include "GestionFichier.h"
#include "ModeExecution.h"
#include "RegleConway.h"
#include "Tests.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// Bilan partagé avec main_tests.cpp ; le moteur et l'affichage restent séparés.
void verifier(bool condition, const char* description);
void rendreVivantes(Grille& grille, const std::vector<std::pair<int, int>>& positions);

void ecrireFichier(const std::string& nom, const std::string& contenu)
{
    std::ofstream sortie(nom);
    sortie << contenu;
    sortie.close();
    if (!sortie) throw std::runtime_error("Impossible de preparer le fichier du test.");
}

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

bool chargementRefuse(const std::string& nom)
{
    try {
        GestionFichier::charger(nom);
    } catch (const std::runtime_error&) {
        return true;
    }
    return false;
}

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

    // Espaces multiples, blancs finaux et fins de ligne Windows sont acceptés.
    ecrireFichier(nom, "2 2\r\n1  0\r\n0 1\r\n\r\n");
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
        "0 3\n1 0 1\n", "2 2\n1 0 1\n0\n", "2 2\n1 0\n\n0 1\n"};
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

bool nomDossierRefuse(const std::string& chemin)
{
    try {
        GestionFichier::nomDossierSortie(chemin);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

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

void testerSauvegardeGeneration()
{
    const std::string dossier = "tmp_test_generations";
    std::filesystem::remove_all(dossier);
    std::filesystem::create_directories(dossier);

    Grille grille(2, 3);
    rendreVivantes(grille, {{0, 0}, {0, 2}, {1, 1}});

    // Nom du fichier : iteration_N.txt, comme prévu dans le cahier.
    const std::string chemin = GestionFichier::sauvegarder(grille, dossier, 7);
    verifier(chemin == dossier + "/iteration_7.txt", "nom du fichier de la generation");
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

    // Plusieurs générations calculées donnent des fichiers distincts.
    const std::string deux = GestionFichier::sauvegarder(grille, dossier, 2);
    const std::string douze = GestionFichier::sauvegarder(grille, dossier, 12);
    verifier(deux == dossier + "/iteration_2.txt" && douze == dossier + "/iteration_12.txt",
        "numeros deux et douze");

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
        GestionFichier::sauvegarder(grille, "tmp_test_absent", 1);
    } catch (const std::runtime_error&) {
        dossierRefuse = true;
    }
    verifier(dossierRefuse, "dossier inexistant refuse");
    std::filesystem::remove_all(dossier);
}

void testerProtectionsFichiers()
{
    Grille grille(1, 1);
    const std::string dossier = GestionFichier::creerDossierSortie("protection.txt");
    const std::string chemin = GestionFichier::sauvegarder(grille, dossier, 1);
    bool refuse = false;
    try { GestionFichier::sauvegarder(grille, dossier, 1); }
    catch (const std::runtime_error&) { refuse = true; }
    verifier(refuse && GestionFichier::charger(chemin).identique(grille), "export existant non ecrase");
    refuse = false;
    try { GestionFichier::creerDossierSortie("protection.txt"); }
    catch (const std::runtime_error&) { refuse = true; }
    verifier(refuse, "dossier non vide refuse");
    refuse = false;
    try { GestionFichier::sauvegarder(grille, dossier, 0); }
    catch (const std::invalid_argument&) { refuse = true; }
    verifier(refuse, "generation zero non exportee");
    std::filesystem::create_symlink("cible_absente", std::filesystem::path(dossier) / "iteration_2.txt");
    refuse = false;
    try { GestionFichier::sauvegarder(grille, dossier, 2); }
    catch (const std::runtime_error&) { refuse = true; }
    verifier(refuse, "lien symbolique de sortie refuse");
    std::filesystem::create_directory_symlink(dossier, "lien_out");
    refuse = false;
    try { GestionFichier::creerDossierSortie("lien.txt"); }
    catch (const std::runtime_error&) { refuse = true; }
    verifier(refuse, "dossier de sortie symbolique refuse");
}

// Ce mode de test avance vraiment le moteur ; il n'est pas une simulation factice.
class ModeDeTest : public ModeExecution {
private:
    int& destructions;
public:
    explicit ModeDeTest(int& compteur) : destructions(compteur) {}
    ~ModeDeTest() override { ++destructions; }
    void executer(Jeu& jeu) override { jeu.avancer(); }
};

void testerModeExecutionIntegre()
{
    int destructions = 0;
    {
        std::unique_ptr<ModeExecution> mode = std::make_unique<ModeDeTest>(destructions);
        Jeu jeu(Grille(1, 1), std::make_unique<RegleConway>(), 1);
        mode->executer(jeu);
        verifier(jeu.getIteration() == 1 && jeu.estStable(), "mode appele via son interface");
    }
    verifier(destructions == 1, "destructeur virtuel du mode");
}

// Les noms fixes des anciens tests sont confinés dans un dossier exclusivement créé ici.
void testerFichiersIntegres()
{
    const auto origine = std::filesystem::current_path();
    const auto temporaire = std::filesystem::temp_directory_path()
        / ("poo-tests-fichiers-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (!std::filesystem::create_directory(temporaire)) {
        verifier(false, "creation du dossier temporaire");
        return;
    }
    try {
        std::filesystem::current_path(temporaire);
        testerLectureDimensions();
        testerChargementGrille();
        testerDossierSortie();
        testerSauvegardeGeneration();
        testerProtectionsFichiers();
    } catch (const std::exception& erreur) {
        verifier(false, "exception inattendue pendant les tests de fichiers");
        std::cerr << erreur.what() << '\n';
    }
    std::filesystem::current_path(origine);
    std::filesystem::remove_all(temporaire);
}

// Vérifie le contrat du comparateur, y compris une attente fausse et une limite négative.
void testerVerificateurParametrable()
{
    Grille initiale(3, 3);
    initiale.definirEtat(0, 0, true);
    const Grille vide(3, 3);
    verifier(Tests::verifierGrille(initiale, initiale, 0), "grille attendue a t=0");
    verifier(!Tests::verifierGrille(initiale, vide, 0), "attente fausse detectee");
    verifier(Tests::verifierGrille(initiale, vide, 1), "grille attendue apres une transition");
    verifier(Tests::verifierGrille(initiale, vide, 100), "point fixe atteint avant t");
    verifier(initiale.cellule(0, 0).estVivante(), "verificateur sans modification de l'entree");
    bool refuse = false;
    try { Tests::verifierGrille(initiale, vide, -1); }
    catch (const std::invalid_argument&) { refuse = true; }
    verifier(refuse, "iterations negatives refusees par le verificateur");
}
