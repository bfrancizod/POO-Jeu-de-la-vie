# Variables simples pour ne pas répéter les longues commandes de compilation.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -g
SOURCES = src/EtatVivant.cpp src/EtatMort.cpp src/Cellule.cpp src/Grille.cpp \
          src/RegleConway.cpp src/Jeu.cpp src/GestionFichier.cpp src/ModeConsole.cpp
# Une modification d'un en-tête déclenche la recompilation.
ENTETES = $(wildcard include/*.h)

.PHONY: all console run test clean
all: bin/jeu_de_la_vie
console: bin/jeu_de_la_vie_console

bin/jeu_de_la_vie_console: src/main.cpp $(SOURCES) $(ENTETES)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) src/main.cpp $(SOURCES) -o bin/jeu_de_la_vie_console

# À cette étape, le programme par défaut est aussi la version console.
bin/jeu_de_la_vie: bin/jeu_de_la_vie_console
	cp bin/jeu_de_la_vie_console bin/jeu_de_la_vie

# Démonstration sur une copie : les anciennes sorties ne sont jamais effacées.
run: all
	@dossier=$$(mktemp -d) && cp grilles/oscillateur.txt "$$dossier/oscillateur.txt" && \
	./bin/jeu_de_la_vie "$$dossier/oscillateur.txt" --iterations 5

bin/tests: tests/main_tests.cpp tests/tests_fichiers.cpp tests/Tests.cpp tests/Tests.h $(SOURCES) $(ENTETES)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) tests/main_tests.cpp tests/tests_fichiers.cpp tests/Tests.cpp $(SOURCES) -o bin/tests

test: bin/tests console
	./bin/tests
	python3 tests/test_cli.py

# Uniquement les fichiers de compilation, jamais les grilles ni leurs sorties.
clean:
	rm -rf bin build
