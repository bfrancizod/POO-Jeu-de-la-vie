# Sources communes : le moteur et la console ne dépendent pas de SFML.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -g
SOURCES = src/EtatVivant.cpp src/EtatMort.cpp src/Cellule.cpp src/Grille.cpp \
          src/RegleConway.cpp src/Jeu.cpp src/GestionFichier.cpp src/ModeConsole.cpp
ENTETES = $(filter-out include/ModeGraphique.h,$(wildcard include/*.h))
TESTS = tests/main_tests.cpp tests/Tests.cpp

# Seule la cible graphique utilise SFML 3, testée en version 3.1.0.
SFML_DISPONIBLE := $(shell pkg-config --atleast-version=3.0 sfml-graphics 2>/dev/null && echo oui)
SFML_CFLAGS = $(shell pkg-config --cflags sfml-graphics sfml-window sfml-system)
SFML_LIBS = $(shell pkg-config --libs sfml-graphics sfml-window sfml-system)

.PHONY: all console graphique run test clean
# La première cible reste le programme, pas les tests.
ifeq ($(SFML_DISPONIBLE),oui)
all: graphique
else
all: console
	cp bin/jeu_de_la_vie_console bin/jeu_de_la_vie
endif

# Dans une recette, $@ représente le nom du fichier à construire.
console: bin/jeu_de_la_vie_console
bin/jeu_de_la_vie_console: src/main.cpp $(SOURCES) $(ENTETES)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) src/main.cpp $(SOURCES) -o $@

ifeq ($(SFML_DISPONIBLE),oui)
# Un binaire graphique séparé évite de confondre les deux configurations.
# Chaque appel recopie le bon binaire, même si SFML a changé depuis le dernier make.
graphique: bin/jeu_de_la_vie_graphique
	cp bin/jeu_de_la_vie_graphique bin/jeu_de_la_vie
bin/jeu_de_la_vie_graphique: src/main.cpp src/ModeGraphique.cpp include/ModeGraphique.h $(SOURCES) $(ENTETES)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SFML_CFLAGS) -DAVEC_SFML src/main.cpp src/ModeGraphique.cpp $(SOURCES) -o $@ $(SFML_LIBS)
else
graphique:
	@echo "Erreur : SFML 3 et ses fichiers pkg-config sont requis pour make graphique." >&2
	@exit 1
endif

# Démonstration isolée : aucun ancien export utilisateur n'est supprimé.
run: all
	@dossier=$$(mktemp -d) && cp grilles/oscillateur.txt "$$dossier/oscillateur.txt" && \
	./bin/jeu_de_la_vie "$$dossier/oscillateur.txt" --iterations 5

bin/tests: $(TESTS) tests/Tests.h $(SOURCES) $(ENTETES)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(TESTS) $(SOURCES) -o $@

test: bin/tests
	./bin/tests

clean:
	rm -rf bin build
