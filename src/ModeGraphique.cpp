#include "ModeGraphique.h"
#include <algorithm>
#include <stdexcept>
#include <string>

ModeGraphique::ModeGraphique(int delaiMs) : delaiMs(delaiMs)
{
    if (delaiMs < 20 || delaiMs > 5000) {
        throw std::invalid_argument("Delai attendu entre 20 et 5000 ms.");
    }
}

bool ModeGraphique::traiterEvenements(Jeu& jeu, sf::Clock& horloge)
{
    // SFML 3 renvoie un optional ; la boucle vide les événements sans attendre.
    // auto laisse le compilateur déduire le type ; la boucle finit quand il n’y a plus d’événement.
    while (auto evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
            return false;
        }
        if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            const auto code = touche->code;
            int numero = 0;
            if (code == sf::Keyboard::Key::Num1 || code == sf::Keyboard::Key::Numpad1) {
                numero = 1;
            }
            if (code == sf::Keyboard::Key::Num2 || code == sf::Keyboard::Key::Numpad2) {
                numero = 2;
            }
            if (code == sf::Keyboard::Key::Num3 || code == sf::Keyboard::Key::Numpad3) {
                numero = 3;
            }
            if (numero != 0 && placerMotif(jeu, numero)) {
                horloge.restart(); // Laisser un délai entier pour voir le motif posé.
            }
            if (code == sf::Keyboard::Key::Escape) {
                fenetre.close();
                return false;
            }
            if (code == sf::Keyboard::Key::Up || code == sf::Keyboard::Key::Add
                || code == sf::Keyboard::Key::Equal) {
                delaiMs = std::max(20, delaiMs - 20);
            }
            if (code == sf::Keyboard::Key::Down || code == sf::Keyboard::Key::Subtract
                || code == sf::Keyboard::Key::Hyphen) {
                delaiMs = std::min(5000, delaiMs + 20);
            }
        }
    }
    return true;
}

bool ModeGraphique::placerMotif(Jeu& jeu, int numero)
{
    // Les coordonnées indiquent seulement les cellules à rendre vivantes.
    // Les autres cases de la grille sont conservées.
    std::vector<std::pair<int, int>> motif;
    if (numero == 1) {
        motif = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    } else if (numero == 2) {
        motif = {{0, 0}, {0, 1}, {0, 2}};
    } else if (numero == 3) {
        motif = {{0, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}};
    }
    const Grille& grille = jeu.getGrille();
    const auto taille = fenetre.getSize();
    if (taille.x == 0 || taille.y == 0) {
        return false;
    }
    const auto souris = sf::Mouse::getPosition(fenetre);
    // Le centre sert d’ancre si le pointeur de la souris est hors de la fenêtre.
    int ligne = grille.getLignes() / 2;
    int colonne = grille.getColonnes() / 2;
    if (souris.x >= 0 && souris.y >= 0
        && static_cast<unsigned int>(souris.x) < taille.x
        && static_cast<unsigned int>(souris.y) < taille.y) {
        // Même découpage que le dessin, y pour les lignes et x pour les colonnes.
        ligne = static_cast<int>(1LL * souris.y * grille.getLignes() / taille.y);
        colonne = static_cast<int>(1LL * souris.x * grille.getColonnes() / taille.x);
    }
    return jeu.placerMotif(ligne, colonne, motif);
}

void ModeGraphique::afficher(const Grille& grille)
{
    const auto taille = fenetre.getSize();
    // Fenêtre réduite : aucune division par zéro.
    if (taille.x == 0 || taille.y == 0) {
        return;
    }
    const float largeur = static_cast<float>(taille.x);
    const float hauteur = static_cast<float>(taille.y);
    // Une vue en pixels permet de recalculer les cases après un redimensionnement.
    fenetre.setView(sf::View(sf::FloatRect({0.f, 0.f}, {largeur, hauteur})));
    const float largeurCase = largeur / grille.getColonnes();
    const float hauteurCase = hauteur / grille.getLignes();
    // Le petit espace sépare les cases, mais disparaît si elles sont trop petites.
    float espace = 0.f;
    if (largeurCase >= 4.f && hauteurCase >= 4.f) {
        espace = 1.f;
    }
    sf::RectangleShape rectangle({largeurCase - espace, hauteurCase - espace});
    fenetre.clear(sf::Color(24, 28, 36)); // Le fond représente les cellules mortes.
    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            const Cellule& cellule = grille.cellule(ligne, colonne);
            if (cellule.estObstacle()) {
                // Orange : obstacle vivant ; bleu : obstacle mort.
                if (cellule.estVivante()) {
                    rectangle.setFillColor(sf::Color(245, 158, 11));
                } else {
                    rectangle.setFillColor(sf::Color(59, 130, 246));
                }
            } else {
                rectangle.setFillColor(sf::Color(235, 239, 244));
            }
            if (cellule.estVivante() || cellule.estObstacle()) {
                rectangle.setPosition({colonne * largeurCase, ligne * hauteurCase});
                fenetre.draw(rectangle); // Un seul rectangle réutilisé pour toutes les cellules.
            }
        }
    }
    fenetre.display();
}

void ModeGraphique::executer(Jeu& jeu)
{
    fenetre.create(sf::VideoMode({900, 700}), "Jeu de la vie - iteration 0");
    fenetre.setFramerateLimit(60);
    // Maintenir une touche ne doit pas poser le même motif à répétition.
    fenetre.setKeyRepeatEnabled(false);
    afficher(jeu.getGrille()); // La génération initiale est visible avant le premier calcul.
    sf::Clock horloge;
    while (fenetre.isOpen()) {
        const int ancienDelai = delaiMs;
        // Ne pas avancer après une demande de fermeture.
        if (!traiterEvenements(jeu, horloge)) {
            break;
        }
        if (ancienDelai != delaiMs) {
            horloge.restart();
        }
        // Aucun sleep bloquant : les événements restent traités à chaque frame.
        if (!jeu.estTermine() && horloge.getElapsedTime().asMilliseconds() >= delaiMs) {
            jeu.avancer();
            horloge.restart(); // Au plus une génération par passage dans la boucle.
        }
        std::string etat = "en cours";
        if (jeu.estTermine()) {
            etat = "limite atteinte";
            if (jeu.estStable()) {
                etat = "stable";
            }
        }
        fenetre.setTitle("Jeu de la vie - iteration " + std::to_string(jeu.getIteration())
            + " - delai " + std::to_string(delaiMs) + " ms - " + etat
            + " - motifs : 1 bloc, 2 oscillateur, 3 planeur");
        afficher(jeu.getGrille());
    }
}
