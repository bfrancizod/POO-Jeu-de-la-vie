#include "GestionFichier.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {
// Partage la lecture de l'en-tête entre lireDimensions et charger, sans rouvrir le fichier.
void lireEntete(std::ifstream& fichier, const std::string& chemin, int& lignes, int& colonnes)
{
    std::string texte;
    if (!std::getline(fichier, texte)) {
        throw std::runtime_error("Fichier vide ou illisible : " + chemin);
    }
    std::istringstream flux(texte);
    int nombreLignes = 0;
    int nombreColonnes = 0;
    std::string surplus;
    char separateur = ' ';
    // Lire un séparateur empêche d'accepter "1+2" comme deux dimensions.
    if (!(flux >> nombreLignes) || !flux.get(separateur)
        || (separateur != ' ' && separateur != '\t')
        || !(flux >> nombreColonnes) || flux >> surplus
        || nombreLignes <= 0 || nombreColonnes <= 0) {
        throw std::runtime_error("Deux dimensions positives attendues, ligne 1 : " + chemin);
    }
    if (1LL * nombreLignes * nombreColonnes > 1000000) {
        throw std::invalid_argument("Maximum 1 000 000 cellules : " + chemin);
    }
    // Les références transmettent les dimensions à l’appelant seulement si tout est valide.
    lignes = nombreLignes;
    colonnes = nombreColonnes;
}
}

void GestionFichier::lireDimensions(const std::string& chemin, int& lignes, int& colonnes)
{
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);
    }
    lireEntete(fichier, chemin, lignes, colonnes);
}

Grille GestionFichier::charger(const std::string& chemin)
{
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible d'ouvrir : " + chemin);
    }
    int lignes = 0;
    int colonnes = 0;
    lireEntete(fichier, chemin, lignes, colonnes);
    Grille grille(lignes, colonnes);
    std::string texte;
    std::string valeur;
    for (int ligne = 0; ligne < lignes; ++ligne) {
        const std::string contexte = chemin + ", ligne " + std::to_string(ligne + 2);
        if (!std::getline(fichier, texte)) {
            throw std::runtime_error("Ligne manquante : " + contexte);
        }
        // Chaque ligne possède son propre flux : une ligne courte ne prend pas
        // silencieusement les valeurs de la suivante.
        std::istringstream flux(texte);
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            if (!(flux >> valeur) || (valeur != "0" && valeur != "1")) {
                throw std::runtime_error("Valeur 0 ou 1 attendue : " + contexte);
            }
            grille.definirEtat(ligne, colonne, valeur == "1");
        }
        if (flux >> valeur) {
            throw std::runtime_error("Trop de colonnes : " + contexte);
        }
    }
    // Après la matrice, seules des lignes vides ou composées de blancs sont acceptées.
    while (std::getline(fichier, texte)) {
        std::istringstream flux(texte);
        if (flux >> valeur) {
            throw std::runtime_error("Donnees en trop : " + chemin);
        }
    }
    if (fichier.bad()) {
        throw std::runtime_error("Erreur de lecture : " + chemin);
    }
    return grille;
}

std::string GestionFichier::nomDossierSortie(const std::string& cheminEntree)
{
    const std::filesystem::path entree(cheminEntree);
    if (cheminEntree.empty() || entree.filename().empty()
        || entree.filename() == "." || entree.filename() == "..") {
        throw std::invalid_argument("Chemin d'entree invalide : " + cheminEntree);
    }
    // parent_path garde le dossier ; stem retire la dernière extension du nom.
    // Exemple : grilles/planeur.txt devient grilles/planeur_out.
    return (entree.parent_path() / (entree.stem().string() + "_out")).string();
}

std::string GestionFichier::creerDossierSortie(const std::string& cheminEntree)
{
    namespace fs = std::filesystem;
    const std::string dossier = nomDossierSortie(cheminEntree);
    if (fs::is_symlink(fs::symlink_status(dossier))) {
        throw std::runtime_error("Dossier de sortie symbolique refuse : " + dossier);
    }
    if (fs::exists(dossier)) {
        if (!fs::is_directory(dossier) || !fs::is_empty(dossier)) {
            throw std::runtime_error("Deplacer le dossier de sortie non vide : " + dossier);
        }
    } else {
        fs::create_directory(dossier);
    }
    return dossier;
}

std::string GestionFichier::sauvegarder(const Grille& grille, const std::string& dossier, int numero)
{
    namespace fs = std::filesystem;
    if (numero <= 0) {
        throw std::invalid_argument("Numero d'iteration strictement positif attendu.");
    }
    const fs::path chemin = fs::path(dossier) / ("iteration_" + std::to_string(numero) + ".txt");
    if (fs::exists(chemin) || fs::is_symlink(fs::symlink_status(chemin))) {
        throw std::runtime_error("Export deja present : " + chemin.string());
    }
    std::ofstream fichier(chemin);
    if (!fichier) {
        throw std::runtime_error("Impossible de creer : " + chemin.string());
    }
    fichier << grille.getLignes() << ' ' << grille.getColonnes() << '\n';
    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            if (colonne > 0) {
                fichier << ' ';
            }
            fichier << grille.cellule(ligne, colonne).estVivante();
        }
        fichier << '\n';
    }
    // La fermeture peut aussi révéler une erreur d'écriture (par exemple un disque plein).
    fichier.close();
    if (!fichier) {
        throw std::runtime_error("Ecriture incomplete : " + chemin.string());
    }
    return chemin.string();
}
