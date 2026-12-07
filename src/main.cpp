#include "GestionFichier.h"
#include "ModeConsole.h"
// Le Makefile définit AVEC_SFML uniquement pour la compilation graphique.
// Le binaire console peut ainsi être construit sans inclure SFML.
#ifdef AVEC_SFML
#include "ModeGraphique.h"
#endif
#include "RegleConway.h"
#include <climits>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

// Ce namespace limite ces fonctions d'aide à ce fichier : elles ne font pas partie des classes.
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
        // Cette condition vérifie que valeur * 10 + chiffre ne dépassera pas maximum.
        if (valeur > (maximum - chiffre) / 10) {
            throw std::invalid_argument("Nombre trop grand : " + texte);
        }
        // Exemple : lire '4' après '2' transforme 2 en 24.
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
// argc donne le nombre d'arguments, nom du programme compris.
// argv contient leurs textes : argv[0] est le programme, argv[1] le fichier d'entrée.
int main(int argc, char* argv[])
{
    // Les exceptions standard de lecture, de création et d'exécution sont traitées par le catch final.
    try {
        // L'aide s'utilise seule : elle ne nécessite aucun fichier d'entrée.
        if (argc == 2 && std::string(argv[1]) == "--help") {
            afficherAide();
            return 0;
        }
        // rfind("--", 0) vérifie si le premier argument commence par une option.
        // Si argc < 2, le || évite de lire argv[1], qui n'existe pas.
        if (argc < 2 || std::string(argv[1]).rfind("--", 0) == 0) {
            throw std::invalid_argument("Fichier d'entrée requis ; consulter --help.");
        }
        // Les valeurs par défaut s'appliquent tant qu'aucune option ne les remplace.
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
        // Les options commencent après le chemin du fichier, donc à l'indice 2.
        for (int indice = 2; indice < argc; ++indice) {
            std::string option = argv[indice];
            if (option == "--console" || option == "--graphique") {
                if (modeFourni) {
                    throw std::invalid_argument("Modes répétés ou incompatibles.");
                }
                modeFourni = true;
                // La comparaison produit un booléen : true en graphique, false en console.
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
                // Passer au texte suivant pour lire le chemin du masque.
                // L'incrémentation de la boucle reprendra ensuite à l'option suivante.
                cheminObstacles = argv[++indice];
            } else if (option == "--iterations" || option == "--delai") {
                if (indice + 1 >= argc) {
                    throw std::invalid_argument("Valeur manquante pour " + option);
                }
                // Lire le nombre associé à l'option après avoir vérifié sa présence.
                std::string valeur = argv[++indice];
                if (option == "--iterations") {
                    if (iterationsFournies) {
                        throw std::invalid_argument("--iterations répété.");
                    }
                    iterationsFournies = true;
                    // INT_MAX, fourni par <climits>, est le plus grand int représentable.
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
        // Vérifier après la boucle autorise --delai avant ou après --graphique.
        if (delaiFourni && !graphique) {
            throw std::invalid_argument("--delai nécessite --graphique.");
        }
        // La sélection du mode est polymorphe ; le moteur ne dépend pas de la vue.
        // Le pointeur possédera le mode choisi et le détruira automatiquement à la fin.
        std::unique_ptr<ModeExecution> mode;
#ifndef AVEC_SFML
        // Ce bloc est compilé seulement si la bibliothèque graphique n'est pas utilisée.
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
            // Le masque est chargé séparément ; Grille vérifie qu'il a la bonne taille.
            grille.appliquerObstacles(GestionFichier::charger(cheminObstacles));
        }
        // make_unique crée la règle concrète ; le Jeu en devient le propriétaire.
        Jeu jeu(grille, std::make_unique<RegleConway>(), maxIterations);
#ifdef AVEC_SFML
        if (graphique) {
            mode = std::make_unique<ModeGraphique>(delaiMs);
        } else
#endif
        {
            mode = std::make_unique<ModeConsole>(chemin);
        }
        // L'appel virtuel choisit executer de ModeConsole ou de ModeGraphique.
        // Les deux modes utilisent le même moteur de calcul, contenu dans jeu.
        mode->executer(jeu);
        return 0;
    } catch (const std::exception& erreur) {
        // what() décrit l'erreur ; cerr est le flux prévu pour les messages d'erreur.
        // Le code 1 signale l'échec au terminal, contrairement au code 0 de réussite.
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
}
