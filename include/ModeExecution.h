#pragma once

class Jeu; // Déclaration anticipée : la classe Jeu sera écrite plus tard, une référence suffit ici.

// Classe abstraite commune aux deux modes (console et graphique).
// Elle écrit une seule fois ce qui est identique : le délai entre deux générations.
// Chaque mode choisit lui-même comment lancer la simulation et traiter les événements.
class ModeExecution {
private:
    int delaiMs; // Pause entre deux générations, en millisecondes, jamais négative.
public:
    // Sans argument, le délai est nul : la simulation va aussi vite que possible.
    // Lève invalid_argument si le délai est négatif.
    explicit ModeExecution(int delaiMs = 0);
    // Destructeur virtuel : détruire un mode via un pointeur ModeExecution* appelle
    // bien le destructeur de la classe fille.
    virtual ~ModeExecution() = default;
    // Fonctions virtuelles pures (= 0) : chaque mode DOIT les définir, donc on ne peut pas
    // créer un ModeExecution directement.
    virtual void executer(Jeu& jeu) = 0;
    virtual void traiterEvenements() = 0;
    // Lit ou modifie le délai ; definirDelaiMs lève invalid_argument si le délai est négatif.
    int getDelaiMs() const;
    void definirDelaiMs(int delaiMs);
    // Attend le délai réglé. Identique pour tous les modes, donc non virtuelle.
    void attendre() const;
};
