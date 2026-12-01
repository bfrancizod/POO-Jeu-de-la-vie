#include "EtatVivant.h"
#include "EtatMort.h"
#include <iostream>

// Vérifie les deux états directement, puis à travers leur classe de base.
int main()
{
    EtatVivant etatVivant;
    if (!etatVivant.estVivante()) {
        std::cerr << "Echec : EtatVivant doit renvoyer true.\n";
        return 1;
    }

    // La référence ne copie pas l'objet. L'appel virtuel utilise EtatVivant.
    const EtatCellule& etat = etatVivant;
    if (!etat.estVivante()) {
        std::cerr << "Echec : l'appel via EtatCellule doit renvoyer true.\n";
        return 1;
    }

    EtatMort etatMort;
    if (etatMort.estVivante()) {
        std::cerr << "Echec : EtatMort doit renvoyer false.\n";
        return 1;
    }

    // Même interface, mais cette référence désigne l'état mort.
    const EtatCellule& etatDeBaseMort = etatMort;
    if (etatDeBaseMort.estVivante()) {
        std::cerr << "Echec : l'etat mort via EtatCellule doit renvoyer false.\n";
        return 1;
    }

    std::cout << "Etats vivant et mort : les quatre verifications ont reussi.\n";
    return 0;
}
