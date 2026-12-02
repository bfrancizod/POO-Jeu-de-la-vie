#include "EtatVivant.h"
#include "EtatMort.h"
#include "Cellule.h"
#include <iostream>

// Compteurs réservés aux tests, pour afficher un bilan réel des vérifications.
int nbVerifications = 0;
int nbEchecs = 0;

// Centralise le message d'erreur et poursuit les autres tests après un échec.
void verifier(bool condition, const char* description)
{
    ++nbVerifications;
    if (!condition) {
        ++nbEchecs;
        std::cerr << "Echec : " << description << '\n';
    }
}

// Vérifie le contrat des états directement, puis via leur interface commune.
void testerEtats()
{
    EtatVivant vivant;
    EtatMort mort;
    verifier(vivant.estVivante(), "etat vivant");
    verifier(!mort.estVivante(), "etat mort");
    const EtatCellule& baseVivante = vivant;
    const EtatCellule& baseMorte = mort;
    verifier(baseVivante.estVivante(), "appel virtuel vivant");
    verifier(!baseMorte.estVivante(), "appel virtuel mort");
}

// Vérifie les changements et l'indépendance des cellules copiées ou affectées.
void testerCellules()
{
    Cellule cellule;
    Cellule vivante(true);
    Cellule morte(false);
    verifier(!cellule.estVivante(), "cellule morte par defaut");
    verifier(vivante.estVivante(), "construction vivante");
    verifier(!morte.estVivante(), "construction morte");
    cellule.definirEtat(true);
    verifier(cellule.estVivante(), "mort vers vivant");
    Cellule copie = cellule;
    cellule.definirEtat(false);
    verifier(!cellule.estVivante() && copie.estVivante(), "copie vivante independante");
    cellule.definirEtat(true);
    verifier(cellule.estVivante(), "retour a l'etat vivant");
    copie.definirEtat(false);
    verifier(!copie.estVivante() && cellule.estVivante(), "original independant de sa copie");

    Cellule copieMorte = morte;
    morte.definirEtat(true);
    verifier(!copieMorte.estVivante() && morte.estVivante(), "copie morte independante");
    Cellule affectee;
    affectee = cellule;
    cellule.definirEtat(false);
    verifier(affectee.estVivante() && !cellule.estVivante(), "affectation independante");
    Cellule persistante;
    {
        Cellule locale(true);
        persistante = locale;
    } // locale est détruite ici ; les états partagés doivent rester valides.
    verifier(persistante.estVivante(), "etat valide apres destruction de la source");
}

// Le statut reste non nul dès qu'au moins une vérification échoue.
int main()
{
    testerEtats();
    testerCellules();
    std::cout << nbVerifications << " verifications, " << nbEchecs << " echec(s).\n";
    if (nbEchecs > 0) {
        return 1;
    }
    return 0;
}
