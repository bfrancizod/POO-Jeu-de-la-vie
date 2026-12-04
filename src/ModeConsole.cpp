#include "ModeConsole.h"
#include "GestionFichier.h"
#include <iostream>

ModeConsole::ModeConsole(const std::string& chemin)
    : dossierSortie(GestionFichier::creerDossierSortie(chemin))
{
}

void ModeConsole::executer(Jeu& jeu)
{
    while (!jeu.estTermine()) {
        jeu.avancer();
        GestionFichier::sauvegarder(jeu.getGrille(), dossierSortie, jeu.getIteration());
    }
    std::cout << jeu.getGrille().getLignes() << " lignes, "
              << jeu.getGrille().getColonnes() << " colonnes ; itération "
              << jeu.getIteration() << " ; arrêt : ";
    if (jeu.estStable()) {
        std::cout << "stabilité";
    } else {
        std::cout << "limite atteinte";
    }
    std::cout << ". Sorties : " << dossierSortie << '\n';
}
