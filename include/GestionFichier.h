#pragma once
#include "Grille.h"
#include <string>

// Lit et écrit les grilles dans des fichiers texte.
// Classe utilitaire : elle ne garde aucune donnée, toutes ses fonctions sont statiques.
class GestionFichier {
public:
    // Lit uniquement la première ligne du fichier : deux entiers strictement positifs,
    // le nombre de lignes puis le nombre de colonnes (par exemple "5 10").
    // Lève runtime_error si le fichier est introuvable ou vide, ou si la première ligne
    // n'est pas exactement deux entiers strictement positifs.
    // lignes et colonnes ne sont modifiés qu'en cas de réussite.
    static void lireDimensions(const std::string& chemin, int& lignes, int& colonnes);
    // Construit la grille décrite par le fichier : une première ligne de dimensions,
    // puis lignes x colonnes valeurs séparées par des espaces, 1 pour vivante, 0 pour morte.
    // Lève runtime_error si le fichier est illisible, si la matrice est incomplète,
    // trop grande ou contient autre chose que 0 et 1. Lève invalid_argument si la grille
    // demandée est trop grande pour Grille.
    static Grille charger(const std::string& chemin);
    // Donne le nom du dossier de sortie : celui du fichier d'entrée, sans son extension,
    // suivi de _out, à côté du fichier. "grilles/planeur.txt" donne "grilles/planeur_out".
    // Lève invalid_argument si le chemin est vide ou se termine par un '/'.
    static std::string nomDossierSortie(const std::string& cheminEntree);
    // Crée ce dossier s'il n'existe pas déjà, puis renvoie son nom.
    // Lève une exception (filesystem_error, de la famille de runtime_error)
    // si la création est impossible, par exemple si un fichier porte déjà ce nom.
    static std::string creerDossierSortie(const std::string& cheminEntree);
    // Écrit la grille dans dossier/generation_NNNN.txt (NNNN : numero sur quatre chiffres),
    // avec le même format que le fichier d'entrée : dimensions, puis la matrice de 0 et de 1.
    // Renvoie le chemin du fichier écrit. Le dossier doit déjà exister.
    // Lève invalid_argument si numero est négatif, runtime_error si l'écriture échoue.
    static std::string sauvegarder(const Grille& grille, const std::string& dossier, int numero);
};
