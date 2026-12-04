#include "Cellule.h"
#include "EtatVivant.h"
#include "EtatMort.h"

Cellule::Cellule(bool vivant) : obstacle(false)
{
    // Réutilise le changement d'état pour initialiser le pointeur dès la construction.
    definirEtat(vivant);
}

void Cellule::definirEtat(bool vivant)
{
    // Une cellule bloquée ne peut pas changer d'état.
    if (obstacle) {
        return;
    }
    // static conserve ces objets jusqu'à la fin du programme.
    // Seul le pointeur de cette cellule change, jamais les objets partagés.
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

bool Cellule::estObstacle() const
{
    return obstacle;
}

void Cellule::definirObstacle(bool valeur)
{
    obstacle = valeur;
}
