#include "Cellule.h"
#include "EtatVivant.h"
#include "EtatMort.h"

Cellule::Cellule(bool vivant)
{
    // static conserve ces objets jusqu'à la fin du programme.
    // Toutes les cellules partagent ces deux états, sans allocation manuelle.
    static const EtatVivant etatVivant;
    static const EtatMort etatMort;
    if (vivant) {
        etat = &etatVivant; // & récupère l'adresse de l'objet.
    } else {
        etat = &etatMort;
    }
}

bool Cellule::estVivante() const
{
    // -> appelle la méthode de l'objet pointé ; l'appel virtuel choisit le bon état.
    return etat->estVivante();
}
