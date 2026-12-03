# Commandes disponibles, même si un fichier porte le même nom.
.PHONY: all run clean test

# Par défaut, make construit l'exécutable du projet.
all: bin/jeu_de_la_vie

# Recompile si une source ou un en-tête a changé, ou si l'exécutable manque.
# -std=c++17 choisit C++17 ; les options -W activent les avertissements.
# -Iinclude indique le dossier des en-têtes ; -g aide au débogage.
bin/jeu_de_la_vie: src/main.cpp src/EtatVivant.cpp src/EtatMort.cpp src/Cellule.cpp src/Grille.cpp src/RegleConway.cpp src/Jeu.cpp include/EtatCellule.h include/EtatVivant.h include/EtatMort.h include/Cellule.h include/Grille.h include/Regle.h include/RegleConway.h include/Jeu.h
	mkdir -p bin
	g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -g src/main.cpp src/EtatVivant.cpp src/EtatMort.cpp src/Cellule.cpp src/Grille.cpp src/RegleConway.cpp src/Jeu.cpp -o bin/jeu_de_la_vie

# Compile si nécessaire, puis lance le programme.
run: all
	./bin/jeu_de_la_vie

# Les tests ont leur propre main, séparé du programme principal.
bin/tests: tests/main_tests.cpp src/EtatVivant.cpp src/EtatMort.cpp src/Cellule.cpp src/Grille.cpp src/RegleConway.cpp src/Jeu.cpp include/EtatCellule.h include/EtatVivant.h include/EtatMort.h include/Cellule.h include/Grille.h include/Regle.h include/RegleConway.h include/Jeu.h
	mkdir -p bin
	g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -g tests/main_tests.cpp src/EtatVivant.cpp src/EtatMort.cpp src/Cellule.cpp src/Grille.cpp src/RegleConway.cpp src/Jeu.cpp -o bin/tests

test: bin/tests
	./bin/tests

# Supprime uniquement les dossiers réservés aux fichiers de compilation.
clean:
	rm -rf bin build
