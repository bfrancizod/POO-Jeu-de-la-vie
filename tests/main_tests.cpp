#include "EtatVivant.h"
#include "EtatMort.h"
#include "Cellule.h"
#include <iostream>

// Vérifie les états, leurs appels virtuels et la construction des cellules.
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

    Cellule cellule;
    if (cellule.estVivante()) {
        std::cerr << "Echec : une cellule doit etre morte par defaut.\n";
        return 1;
    }
    Cellule celluleVivante(true);
    if (!celluleVivante.estVivante()) {
        std::cerr << "Echec : une cellule construite vivante doit etre vivante.\n";
        return 1;
    }
    Cellule celluleMorte(false);
    if (celluleMorte.estVivante()) {
        std::cerr << "Echec : une cellule construite morte doit etre morte.\n";
        return 1;
    }

    std::cout << "Etats et cellules : les sept verifications ont reussi.\n";
    return 0;
}
