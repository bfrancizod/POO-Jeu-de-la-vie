#pragma once
#include "EtatCellule.h"

// Représente l'état vivant et respecte le contrat défini par EtatCellule.
// L'héritage public permet de le manipuler comme un EtatCellule.
class EtatVivant : public EtatCellule {
public:
    // Renvoie toujours true : cet objet représente uniquement l'état vivant.
    // override fait vérifier que la méthode existe bien dans la classe de base.
    bool estVivante() const override;
};
