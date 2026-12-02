#pragma once

// Contrat commun aux règles : calcule le prochain état sans accéder à la grille.
class Regle {
public:
    // vivant est l'état actuel ; nbVoisines doit être compris entre 0 et 8.
    // Renvoie l'état suivant. = 0 impose une définition dans les règles concrètes.
    virtual bool calculer(bool vivant, int nbVoisines) const = 0;
    // Permet de détruire une règle concrète via un pointeur vers Regle.
    virtual ~Regle() = default;
};
