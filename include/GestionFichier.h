#pragma once
#include "Grille.h"
#include <string>

// Persistance des grilles : aucune simulation ni dépendance à SFML.
class GestionFichier {
public:
    // Lit la première ligne et ne modifie les sorties qu'après validation.
    // Refuse les dimensions non positives ou plus d'un million de cellules.
    static void lireDimensions(const std::string& chemin, int& lignes, int& colonnes);
    // Charge exactement L lignes de C valeurs 0/1 ; accepte CRLF et les blancs finaux.
    // Les erreurs indiquent le chemin et, pour la matrice, le numéro de ligne.
    static Grille charger(const std::string& chemin);
    // Donne le chemin sans sa dernière extension, suivi de _out.
    static std::string nomDossierSortie(const std::string& cheminEntree);
    // Crée le dossier, ou accepte un dossier vide ; refuse les liens et sorties non vides.
    static std::string creerDossierSortie(const std::string& cheminEntree);
    // Exporte iteration_N.txt au format d'entrée et renvoie son chemin.
    // N doit être positif ; aucun fichier existant n'est écrasé.
    static std::string sauvegarder(const Grille& grille, const std::string& dossier, int numero);
};
