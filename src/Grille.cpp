#include "Grille.h"
#include <stdexcept>
#include <utility>

// Prépare une matrice de cellules mortes. La liste après ':' initialise
// les attributs avec les paramètres reçus ; aucun fichier n'est lu ici.
Grille::Grille(int lignes, int colonnes, bool torique)
    : lignes(lignes), colonnes(colonnes), torique(torique)
{
    // Vérifier avant toute allocation : une taille négative serait convertie
    // en un entier positif énorme. 1LL évite un débordement lors du produit.
    if (lignes <= 0 || colonnes <= 0 || 1LL * lignes * colonnes > 1000000) {
        throw std::invalid_argument("Dimensions invalides : maximum 1 000 000 cellules.");
    }
    // Le premier vector contient les lignes ; chaque ligne contient ses colonnes.
    // Ainsi, cellules[2][4] désigne la troisième ligne et la cinquième colonne.
    cellules.resize(lignes);
    for (int ligne = 0; ligne < lignes; ++ligne) {
        // Chaque nouvelle Cellule est morte grâce à son constructeur par défaut.
        cellules[ligne].resize(colonnes);
    }
}

// Consulte le mode de voisinage sans modifier la grille.
bool Grille::estTorique() const
{
    return torique;
}

// Relie les bords si valeur vaut true ; les états des cellules sont conservés.
void Grille::definirTorique(bool valeur)
{
    torique = valeur;
}

// Les accesseurs donnent les dimensions sans exposer les attributs privés.
int Grille::getLignes() const
{
    return lignes;
}

// Renvoie le nombre de cases présentes dans chaque ligne.
int Grille::getColonnes() const
{
    return colonnes;
}

// Les indices commencent à 0 : pour 5 lignes, les lignes valides vont de 0 à 4.
// Les quatre conditions doivent être vraies pour autoriser l'accès.
bool Grille::coordonneesValides(int ligne, int colonne) const
{
    return ligne >= 0 && ligne < lignes && colonne >= 0 && colonne < colonnes;
}

// Renvoie la cellule existante par référence pour éviter une copie.
// const permet de la consulter, mais interdit de la modifier par cette référence.
const Cellule& Grille::cellule(int ligne, int colonne) const
{
    if (!coordonneesValides(ligne, colonne)) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }
    return cellules[ligne][colonne];
}

// Modifie une seule case ; la Cellule conserve elle-même son état si elle est un obstacle.
void Grille::definirEtat(int ligne, int colonne, bool vivant)
{
    // Vérifier avant d'accéder à la matrice : un accès hors limites serait un bug grave.
    if (!coordonneesValides(ligne, colonne)) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }
    // On délègue à la cellule : c'est elle qui choisit l'état partagé vivant ou mort.
    cellules[ligne][colonne].definirEtat(vivant);
}

// Bloque ou débloque la case demandée sans changer son état vivant ou mort.
void Grille::definirObstacle(int ligne, int colonne, bool valeur)
{
    if (!coordonneesValides(ligne, colonne)) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }
    cellules[ligne][colonne].definirObstacle(valeur);
}

// Le masque est une seconde grille : ses 1 désignent les positions à bloquer.
// Vérifier sa taille avant le parcours évite d'appliquer seulement une partie du masque.
void Grille::appliquerObstacles(const Grille& masque)
{
    if (lignes != masque.lignes || colonnes != masque.colonnes) {
        throw std::invalid_argument("Le masque d'obstacles doit avoir les dimensions de la grille.");
    }
    // Ici, un 1 du masque signifie « bloquée », pas « rendre la cellule vivante ».
    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            definirObstacle(ligne, colonne, masque.cellule(ligne, colonne).estVivante());
        }
    }
}

// Compte les voisines vivantes, sans modifier de cellule ni appliquer Conway.
// Le moteur utilisera ce nombre pour calculer la génération suivante.
int Grille::compterVoisines(int ligne, int colonne) const
{
    if (!coordonneesValides(ligne, colonne)) {
        throw std::out_of_range("Coordonnees hors de la grille.");
    }
    int nbVoisines = 0;
    // Au maximum huit voisines. Sur les petites grilles toriques, plusieurs
    // décalages peuvent mener à la même case : on mémorise les cases visitées.
    std::pair<int, int> visitees[8];
    // Un objet std::pair regroupe deux entiers : la ligne et la colonne d'une case.
    // Seules les nbVisitees premières entrées du tableau doivent être consultées.
    int nbVisitees = 0;
    // On parcourt le carré 3x3 centré sur la cellule : décalages de -1, 0 et +1.
    for (int decalageLigne = -1; decalageLigne <= 1; ++decalageLigne) {
        for (int decalageColonne = -1; decalageColonne <= 1; ++decalageColonne) {
            // Le décalage (0, 0) est la cellule elle-même : on ne la compte pas.
            if (decalageLigne == 0 && decalageColonne == 0) {
                continue;
            }
            int ligneVoisine = ligne + decalageLigne;
            int colonneVoisine = colonne + decalageColonne;
            if (torique) {
                // Ajouter la dimension avant le modulo évite un indice négatif.
                // Exemple avec 5 colonnes : -1 devient 4 et 5 devient 0.
                ligneVoisine = (ligneVoisine + lignes) % lignes;
                colonneVoisine = (colonneVoisine + colonnes) % colonnes;
                // Sur une grille 1x1, le raccordement ramène toujours au centre.
                if (ligneVoisine == ligne && colonneVoisine == colonne) {
                    continue;
                }
                bool dejaVisitee = false;
                // Sur une grille 1x2, gauche et droite mènent à la même voisine.
                // make_pair construit les coordonnées à comparer aux cases déjà visitées.
                for (int indice = 0; indice < nbVisitees; ++indice) {
                    if (visitees[indice] == std::make_pair(ligneVoisine, colonneVoisine)) {
                        dejaVisitee = true;
                        break; // La case est déjà comptée : inutile de poursuivre la recherche.
                    }
                }
                if (dejaVisitee) {
                    continue;
                }
                visitees[nbVisitees] = {ligneVoisine, colonneVoisine};
                ++nbVisitees;
            }
            // En mode classique, on ignore simplement les cases hors de la grille.
            // Avec &&, la cellule est lue uniquement si les coordonnées sont valides.
            // Un obstacle vivant compte aussi : seul l'état vivant est interrogé ici.
            if (coordonneesValides(ligneVoisine, colonneVoisine)
                && cellules[ligneVoisine][colonneVoisine].estVivante()) {
                ++nbVoisines;
            }
        }
    }
    return nbVoisines;
}

// Compare le contenu logique, et non les adresses des cellules.
// Le moteur s'en sert pour détecter deux générations successives identiques.
bool Grille::identique(const Grille& autre) const
{
    // Deux grilles de dimensions différentes ne peuvent pas être identiques.
    // Ce test vient en premier : il évite de lire hors des limites de l'autre grille.
    if (lignes != autre.lignes || colonnes != autre.colonnes || torique != autre.torique) {
        return false;
    }
    for (int ligne = 0; ligne < lignes; ++ligne) {
        for (int colonne = 0; colonne < colonnes; ++colonne) {
            // On compare les états et le masque. Une classe peut lire les attributs
            // privés d'un autre objet de la même classe : autre.cellules est autorisé.
            if (cellules[ligne][colonne].estVivante()
                != autre.cellules[ligne][colonne].estVivante()
                || cellules[ligne][colonne].estObstacle() != autre.cellules[ligne][colonne].estObstacle()) {
                return false;
            }
        }
    }
    // Aucun écart trouvé après le parcours complet : les deux grilles sont identiques.
    return true;
}
