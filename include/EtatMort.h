#pragma once
#include "EtatCellule.h"

// Représente l'état mort en respectant le contrat commun aux états.
class EtatMort : public EtatCellule {
public:
    // Renvoie toujours false, sans modifier l'objet.
    bool estVivante() const override;
};
