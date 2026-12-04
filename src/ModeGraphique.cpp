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

bool ModeGraphique::traiterEvenements()
{
    // SFML 3 renvoie un optional ; la boucle vide les événements sans attendre.
    while (auto evenement = fenetre.pollEvent()) {
        if (evenement->is<sf::Event::Closed>()) {
            fenetre.close();
            return false;
        }
        if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>()) {
            const auto code = touche->code;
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

void ModeGraphique::afficher(const Grille& grille)
{
    const auto taille = fenetre.getSize();
    if (taille.x == 0 || taille.y == 0) return; // Fenêtre réduite : aucune division par zéro.
    const float largeur = static_cast<float>(taille.x);
    const float hauteur = static_cast<float>(taille.y);
    // Une vue en pixels permet de recalculer les cases après un redimensionnement.
    fenetre.setView(sf::View(sf::FloatRect({0.f, 0.f}, {largeur, hauteur})));
    const float largeurCase = largeur / grille.getColonnes();
    const float hauteurCase = hauteur / grille.getLignes();
    float espace = 0.f;
    if (largeurCase >= 4.f && hauteurCase >= 4.f) espace = 1.f;
    sf::RectangleShape rectangle({largeurCase - espace, hauteurCase - espace});
    rectangle.setFillColor(sf::Color(235, 239, 244));
    fenetre.clear(sf::Color(24, 28, 36)); // Le fond représente les cellules mortes.
    for (int ligne = 0; ligne < grille.getLignes(); ++ligne) {
        for (int colonne = 0; colonne < grille.getColonnes(); ++colonne) {
            const Cellule& cellule = grille.cellule(ligne, colonne);
            if (cellule.estObstacle()) {
                // Orange : obstacle vivant ; bleu : obstacle mort.
                if (cellule.estVivante()) rectangle.setFillColor(sf::Color(245, 158, 11));
                else rectangle.setFillColor(sf::Color(59, 130, 246));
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
    fenetre.setKeyRepeatEnabled(false);
    afficher(jeu.getGrille()); // La génération initiale est visible avant le premier calcul.
    sf::Clock horloge;
    while (fenetre.isOpen()) {
        const int ancienDelai = delaiMs;
        if (!traiterEvenements()) break; // Ne pas avancer après une demande de fermeture.
        if (ancienDelai != delaiMs) horloge.restart();
        // Aucun sleep bloquant : les événements restent traités à chaque frame.
        if (!jeu.estTermine() && horloge.getElapsedTime().asMilliseconds() >= delaiMs) {
            jeu.avancer();
            horloge.restart(); // Au plus une génération par passage dans la boucle.
        }
        std::string etat = "en cours";
        if (jeu.estTermine()) {
            etat = "limite atteinte";
            if (jeu.estStable()) etat = "stable";
        }
        fenetre.setTitle("Jeu de la vie - iteration " + std::to_string(jeu.getIteration())
            + " - delai " + std::to_string(delaiMs) + " ms - " + etat);
        afficher(jeu.getGrille());
    }
}
