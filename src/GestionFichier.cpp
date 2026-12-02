#include "GestionFichier.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

void GestionFichier::lireDimensions(const std::string& chemin, int& lignes, int& colonnes)
{
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir le fichier : " + chemin);
    }
    // On isole la première ligne : le reste du fichier ne nous concerne pas ici.
    std::string premiereLigne;
    if (!std::getline(fichier, premiereLigne)) {
        throw std::runtime_error("Fichier vide : " + chemin);
    }
    // Un istringstream se lit comme un fichier, mais à partir d'un texte déjà en mémoire.
    std::istringstream flux(premiereLigne);
    int lecturesLignes = 0;
    int lecturesColonnes = 0;
    if (!(flux >> lecturesLignes >> lecturesColonnes)) {
        throw std::runtime_error("La premiere ligne doit contenir deux entiers : " + chemin);
    }
    // S'il reste un mot après les deux entiers, la ligne contient autre chose.
    std::string reste;
    if (flux >> reste) {
        throw std::runtime_error("La premiere ligne doit contenir exactement deux entiers : " + chemin);
    }
    if (lecturesLignes <= 0 || lecturesColonnes <= 0) {
        throw std::runtime_error("Les dimensions doivent etre strictement positives : " + chemin);
    }
    // Les sorties ne changent qu'ici, une fois toutes les vérifications passées.
    lignes = lecturesLignes;
    colonnes = lecturesColonnes;
}

Grille GestionFichier::charger(const std::string& chemin)
{
    int lignes = 0;
    int colonnes = 0;
    lireDimensions(chemin, lignes, colonnes);
    // Grille vérifie elle-même les dimensions trop grandes (invalid_argument).
    Grille grille(lignes, colonnes);

    // On rouvre le fichier pour lire la matrice, après avoir sauté la première ligne.
    std::ifstream fichier(chemin);
    std::string premiereLigne;
    std::getline(fichier, premiereLigne);

    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            // On lit un mot entier : "1" est valide, mais "11", "1.0" ou "x" ne le sont pas.
            std::string valeur;
            if (!(fichier >> valeur)) {
                throw std::runtime_error("Matrice incomplete : il manque des valeurs dans " + chemin);
            }
            if (valeur == "1") {
                grille.definirEtat(ligne, colonne, true);
            } else if (valeur != "0") {
                throw std::runtime_error("Valeur invalide '" + valeur + "' (0 ou 1 attendu) dans " + chemin);
            }
        }
    }
    // Plus aucune valeur ne doit suivre : sinon le fichier ne correspond pas aux dimensions.
    std::string reste;
    if (fichier >> reste) {
        throw std::runtime_error("Matrice trop grande : valeurs en trop dans " + chemin);
    }
    return grille;
}

std::string GestionFichier::nomDossierSortie(const std::string& cheminEntree)
{
    if (cheminEntree.empty() || cheminEntree.back() == '/') {
        throw std::invalid_argument("Chemin d'entree invalide : " + cheminEntree);
    }
    std::string nom = cheminEntree;
    // Position du dernier point et du dernier '/' (npos veut dire "introuvable").
    const std::size_t point = nom.find_last_of('.');
    const std::size_t barre = nom.find_last_of('/');
    // Le nom du fichier commence juste après le dernier '/'.
    const std::size_t debutNom = (barre == std::string::npos) ? 0 : barre + 1;
    // Le point est une extension seulement s'il est dans le nom du fichier,
    // et pas tout au début (un fichier ".cache" n'a pas d'extension).
    if (point != std::string::npos && point > debutNom) {
        nom = nom.substr(0, point);
    }
    return nom + "_out";
}

std::string GestionFichier::creerDossierSortie(const std::string& cheminEntree)
{
    const std::string dossier = nomDossierSortie(cheminEntree);
    // create_directories ne fait rien si le dossier existe déjà : on peut relancer le programme.
    std::filesystem::create_directories(dossier);
    return dossier;
}

std::string GestionFichier::sauvegarder(const Grille& grille, const std::string& dossier, int numero)
{
    if (numero < 0) {
        throw std::invalid_argument("Le numero de generation ne peut pas etre negatif.");
    }
    // Le numéro est complété par des zéros (7 devient 0007) pour que les fichiers restent bien classés.
    std::string numeroTexte = std::to_string(numero);
    while (numeroTexte.size() < 4) {
        numeroTexte = "0" + numeroTexte;
    }
    const std::string chemin = dossier + "/generation_" + numeroTexte + ".txt";

    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ecrire le fichier : " + chemin);
    }
    // Même format que l'entrée : "lignes colonnes", puis une ligne de 0 et de 1 par ligne de grille.
    fichier << grille.getLignes() << ' ' << grille.getColonnes() << '\n';
    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            if (colonne > 0) {
                fichier << ' ';
            }
            fichier << (grille.cellule(ligne, colonne).estVivante() ? '1' : '0');
        }
        fichier << '\n';
    }
    fichier.flush();
    if (!fichier) {
        throw std::runtime_error("Erreur pendant l'ecriture de : " + chemin);
    }
    return chemin;
}
