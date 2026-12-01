#pragma once

// Classe de base commune aux états vivant et mort d'une cellule.
// Elle est abstraite : on ne peut pas créer directement un objet EtatCellule.
class EtatCellule {
public:
    // Renvoie true pour un état vivant et false pour un état mort.
    // virtual permet d'appeler la version de la classe dérivée.
    // = 0 impose aux états concrets de fournir cette méthode.
    // const signifie que la méthode ne modifie pas l'état.
    virtual bool estVivante() const = 0;

    // Le destructeur virtuel permet de détruire correctement un état dérivé
    // même si on le manipule avec un pointeur vers EtatCellule.
    // = default demande au compilateur de fournir le destructeur habituel.
    virtual ~EtatCellule() = default;
};
