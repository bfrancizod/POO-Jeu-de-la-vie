#include "GestionFichier.h"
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
