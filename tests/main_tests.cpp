#include "EtatVivant.h"
#include <iostream>

// Vérifie l'état vivant directement, puis à travers la classe de base.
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

    std::cout << "EtatVivant : les deux verifications ont reussi.\n";
    return 0;
}
