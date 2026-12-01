#include "EtatVivant.h"
#include "EtatMort.h"
#include "Cellule.h"
#include <iostream>

// Vérifie les états, les appels virtuels et les cellules (construction et changements).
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

    cellule.definirEtat(true);
    if (!cellule.estVivante()) {
        std::cerr << "Echec : une cellule morte doit pouvoir devenir vivante.\n";
        return 1;
    }

    Cellule copie = cellule;
    cellule.definirEtat(false);
    if (cellule.estVivante() || !copie.estVivante()) {
        std::cerr << "Echec : changer une cellule ne doit pas changer sa copie.\n";
        return 1;
    }

    cellule.definirEtat(true);
    if (!cellule.estVivante()) {
        std::cerr << "Echec : la cellule doit pouvoir redevenir vivante.\n";
        return 1;
    }

    copie.definirEtat(false);
    if (copie.estVivante() || !cellule.estVivante()) {
        std::cerr << "Echec : changer la copie ne doit pas changer l'original.\n";
        return 1;
    }

    std::cout << "Etats et cellules : les onze verifications ont reussi.\n";
    return 0;
}
