#pragma once
#include "Jeu.h"

// Contrat des vues : elles pilotent le même moteur sans en dupliquer le calcul.
class ModeExecution {
public:
    // jeu est emprunté et peut avancer ; le mode n'en devient pas propriétaire.
    virtual void executer(Jeu& jeu) = 0;
    // Autorise la destruction d'un mode concret via unique_ptr<ModeExecution>.
    virtual ~ModeExecution() = default;
};
