#pragma once
#include "Grille.h"
#include "Regle.h"
#include <memory>

// Possède la grille et sa règle de calcul, sans dépendre de l'affichage.
class Jeu {
private:
    Grille grille; // Grille courante, indépendante de celle fournie au constructeur.
    std::unique_ptr<Regle> regle; // Propriété exclusive : la règle sera détruite automatiquement.
    int iteration; // Nombre de générations calculées, initialement zéro.
    int maxIterations; // Limite de générations, positive ou nulle.
    bool stable; // Indiquera si deux générations successives sont identiques.
public:
    // Reçoit la grille par valeur et prend la propriété de la règle.
    // Refuse une règle nulle ou une limite négative.
    Jeu(Grille grille, std::unique_ptr<Regle> regle, int maxIterations);
    // Calcule une génération entière, sans effet si la simulation est terminée.
    void avancer();
    // Arrêt si la grille est stable ou si la limite a été atteinte.
    bool estTermine() const;
    // Permet aux modes d'expliquer la cause de l'arrêt.
    bool estStable() const;
    // Consulte la grille sans la copier ni autoriser sa modification.
    const Grille& getGrille() const;
    // Renvoie le compteur courant sans le modifier.
    int getIteration() const;
};
