#include "ModeConsole.h"
#include "GestionFichier.h"
#include <iostream>

// Prépare le dossier dès la construction ; un conflit empêche le démarrage des calculs.
ModeConsole::ModeConsole(const std::string& chemin)
    : dossierSortie(GestionFichier::creerDossierSortie(chemin))
{
}

void ModeConsole::executer(Jeu& jeu)
{
    // Avancer avant d’écrire : la génération initiale t=0 n’est pas exportée.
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
