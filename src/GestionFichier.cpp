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
