#pragma once
#include "ModeExecution.h"
#include <string>

// Pilote les générations et les exports ; le calcul reste dans Jeu.
class ModeConsole : public ModeExecution {
private:
    std::string dossierSortie; // Dossier créé à côté du fichier initial.
public:
    // chemin est celui de l'entrée, pas le dossier de sortie.
    explicit ModeConsole(const std::string& chemin);
    // Exporte chaque génération effectivement calculée, y compris la dernière stable.
    void executer(Jeu& jeu) override;
};
