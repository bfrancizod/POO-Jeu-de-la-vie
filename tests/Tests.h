#pragma once
#include "Grille.h"

// Vérificateur paramétrable prévu dans l'UML, indépendant des motifs particuliers.
class Tests {
public:
    // Compare à attendue après iterations transitions au plus, sans modifier les entrées.
    // Un point fixe atteint plus tôt représente aussi la grille mathématique à t.
    static bool verifierGrille(const Grille& initiale, const Grille& attendue, int iterations);
};
