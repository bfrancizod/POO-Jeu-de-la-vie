# Commandes disponibles, même si un fichier porte le même nom.
.PHONY: all run clean

# Par défaut, make construit l'exécutable du projet.
all: bin/jeu_de_la_vie

# Recompile si main.cpp a changé ou si l'exécutable n'existe pas.
# -std=c++17 choisit C++17 ; les options -W activent les avertissements.
# -Iinclude indique le dossier des en-têtes ; -g aide au débogage.
bin/jeu_de_la_vie: src/main.cpp
	mkdir -p bin
	g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude -g src/main.cpp -o bin/jeu_de_la_vie

# Compile si nécessaire, puis lance le programme.
run: all
	./bin/jeu_de_la_vie

# Supprime uniquement les dossiers réservés aux fichiers de compilation.
clean:
	rm -rf bin build
