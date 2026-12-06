#include "GestionFichier.h"
#include "ModeConsole.h"
#ifdef AVEC_SFML
#include "ModeGraphique.h"
#endif
#include "RegleConway.h"
#include <climits>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace {
// Lit un entier positif ou nul, chiffre par chiffre.
// Refuse les caractères en trop et vérifie la limite AVANT la multiplication.
int lireEntier(const std::string& texte, int minimum, int maximum)
{
    if (texte.empty()) {
        throw std::invalid_argument("Nombre manquant.");
    }
    int valeur = 0;
    for (char caractere : texte) {
        if (caractere < '0' || caractere > '9') {
            throw std::invalid_argument("Nombre entier attendu : " + texte);
        }
        int chiffre = caractere - '0'; // Par exemple, '7' - '0' donne le nombre 7.
        if (valeur > (maximum - chiffre) / 10) {
            throw std::invalid_argument("Nombre trop grand : " + texte);
        }
        valeur = valeur * 10 + chiffre;
    }
    if (valeur < minimum) {
        throw std::invalid_argument("Nombre trop petit : " + texte);
    }
    return valeur;
}

// Présente les options sans charger de grille ni démarrer de simulation.
void afficherAide()
{
    std::cout << "Usage : jeu_de_la_vie FICHIER [--console | --graphique]"
              << " [--iterations N] [--delai MS] [--torique] [--obstacles MASQUE]\n"
              << "Défaut : console, 100 transitions ; délai graphique 200 ms.\n"
              << "N >= 0 ; MS entre 20 et 5000. --help : cette aide.\n";
}
}

// Assemble les objets et transforme les exceptions en un message et un code d'échec.
int main(int argc, char* argv[])
{
    try {
        if (argc == 2 && std::string(argv[1]) == "--help") {
            afficherAide();
            return 0;
        }
        if (argc < 2 || std::string(argv[1]).rfind("--", 0) == 0) {
            throw std::invalid_argument("Fichier d'entrée requis ; consulter --help.");
        }
        std::string chemin = argv[1];
        int maxIterations = 100;
        int delaiMs = 200;
        bool graphique = false;
        bool torique = false;
        bool obstaclesFournis = false;
        std::string cheminObstacles;
        // Ces indicateurs permettent de refuser une option donnée plusieurs fois.
        bool modeFourni = false;
        bool iterationsFournies = false;
        bool delaiFourni = false;
        for (int indice = 2; indice < argc; ++indice) {
            std::string option = argv[indice];
            if (option == "--console" || option == "--graphique") {
                if (modeFourni) {
                    throw std::invalid_argument("Modes répétés ou incompatibles.");
                }
                modeFourni = true;
                graphique = option == "--graphique";
            } else if (option == "--torique") {
                if (torique) {
                    throw std::invalid_argument("--torique répété.");
                }
                torique = true;
            } else if (option == "--obstacles") {
                if (obstaclesFournis) {
                    throw std::invalid_argument("--obstacles répété.");
                }
                if (indice + 1 >= argc) {
                    throw std::invalid_argument("Masque manquant pour --obstacles.");
                }
                obstaclesFournis = true;
                cheminObstacles = argv[++indice];
            } else if (option == "--iterations" || option == "--delai") {
                if (indice + 1 >= argc) {
                    throw std::invalid_argument("Valeur manquante pour " + option);
                }
                std::string valeur = argv[++indice];
                if (option == "--iterations") {
                    if (iterationsFournies) {
                        throw std::invalid_argument("--iterations répété.");
                    }
                    iterationsFournies = true;
                    maxIterations = lireEntier(valeur, 0, INT_MAX);
                } else {
                    if (delaiFourni) {
                        throw std::invalid_argument("--delai répété.");
                    }
                    delaiFourni = true;
                    delaiMs = lireEntier(valeur, 20, 5000);
                }
            } else {
                throw std::invalid_argument("Option inconnue : " + option);
            }
        }
        if (delaiFourni && !graphique) {
            throw std::invalid_argument("--delai nécessite --graphique.");
        }
        // La sélection du mode est polymorphe ; le moteur ne dépend pas de la vue.
        std::unique_ptr<ModeExecution> mode;
#ifndef AVEC_SFML
        // Le délai est validé même dans le binaire console, mais seule la vue SFML l’utilise.
        (void)delaiMs;
        if (graphique) {
            throw std::runtime_error("Ce binaire ne contient pas SFML ; utiliser la cible graphique.");
        }
#endif
        // Configurer les bonus avant de transmettre la grille au moteur.
        Grille grille = GestionFichier::charger(chemin);
        grille.definirTorique(torique);
        if (obstaclesFournis) {
            grille.appliquerObstacles(GestionFichier::charger(cheminObstacles));
        }
        Jeu jeu(grille, std::make_unique<RegleConway>(), maxIterations);
#ifdef AVEC_SFML
        if (graphique) {
            mode = std::make_unique<ModeGraphique>(delaiMs);
        } else
#endif
        {
            mode = std::make_unique<ModeConsole>(chemin);
        }
        mode->executer(jeu);
        return 0;
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
}
