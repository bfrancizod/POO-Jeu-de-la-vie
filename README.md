# Jeu de la vie - Projet POO CESI

## Présentation du projet

Ce projet est réalisé dans le cadre du module
de programmation orientée objet du CESI.

L'objectif est de développer le jeu de la vie
de Conway en langage C++.

## Membres du binôme

- Bastien FRANCIZOD
- Moussa Idriss DIAKITE

## Fonctionnement du jeu

Le jeu de la vie est un automate cellulaire.
Chaque cellule peut être vivante ou morte.

Son évolution dépend du nombre de cellules
vivantes présentes autour d'elle.

## Fonctionnalités prévues

- Chargement d'une grille depuis un fichier.
- Calcul des générations successives.
- Détection de la stabilisation.
- Limitation du nombre d'iterations.
- Exécution en mode console.
- Export des générations dans des fichiers.
- Interface graphique avec SFML.
- Réglage de la vitesse de simulation.
- Tests unitaires.

## Fonctionnalités bonus envisagées

- Grille torique.
- Cellules obstacles.
- Placement de motifs.
- Parallélisation des calculs.

## Technologies utilisées

- C++17
- SFML
- Git et GitHub
- Makefile
- UML
- Visual Studio Code

## Méthode de développement

Le projet est développé progressivement.

Chaque fonctionnalité est testée avant
d'être enregistrée dans un commit Git.

Le code doit rester simple, lisible,
structuré et commenté en français.

## État du projet

Moteur et mode console fonctionnels. Le mode graphique reste à intégrer.

## Compiler et lancer la version actuelle

Prérequis : un compilateur `g++` compatible C++17 et l'outil `make`.
Depuis la racine du projet :

```bash
make
make console
make run
make test
make clean
```

- `make` compile les fichiers sources et crée l'exécutable `bin/jeu_de_la_vie`.
- `make console` construit `bin/jeu_de_la_vie_console`, sans dépendance SFML.
- `make run` simule cinq générations d’un oscillateur copié dans un dossier temporaire.
- `make test` vérifie les états, les cellules, les grilles, Conway, le moteur, les fichiers et les arguments du programme.
- `make clean` supprime uniquement les dossiers de compilation `bin/` et `build/`.

Cette version exécute la simulation en console. Elle ne nécessite pas SFML.
Les tests vérifient aussi l'affectation entre cellules et la validité d'un état
après destruction de la cellule copiée. Ils affichent le nombre de vérifications
et d'échecs, et renvoient un statut d'erreur si un test échoue.

La classe `Grille` construit un rectangle de cellules mortes. Les dimensions
doivent être positives et le total est limité à 1 000 000 cellules pour borner
la mémoire utilisée. `getLignes()` et `getColonnes()` donnent ses dimensions.
`cellule(ligne, colonne)` consulte une cellule sans la copier ni permettre de la
modifier. Les indices commencent à zéro ; un accès hors limites est refusé avec
une exception. `definirEtat(ligne, colonne, vivant)` change uniquement la cellule
indiquée : `true` la rend vivante et `false` la rend morte. L'écriture contrôle
les coordonnées comme la lecture.

`compterVoisines(ligne, colonne)` compte les cellules vivantes autour d'une
position, diagonales comprises, sans compter la cellule elle-même. Les positions
hors grille sont ignorées : les bords opposés ne se rejoignent pas.
`identique(autre)` vérifie que deux grilles ont les mêmes dimensions et les mêmes
états à chaque position. Ces méthodes serviront au futur moteur de simulation.

`RegleConway`, qui hérite de `Regle`, calcule l'état suivant d'une cellule : une
cellule vivante survit avec deux ou trois voisines ; une cellule morte naît avec
exactement trois voisines. Cette règle ne lit ni ne modifie la grille.
Les tests comparent ses résultats à deux tableaux attendus, pour une cellule
vivante puis morte, avec chacun des nombres de voisines de 0 à 8.
Ces mêmes cas sont vérifiés via l'interface `Regle` pour contrôler le polymorphisme.

`Jeu` reçoit la grille initiale, une règle et une limite de générations. Il possède
sa grille et sa règle, accessible uniquement à travers l'interface abstraite.
Le compteur commence à zéro ; une règle nulle et une limite négative sont refusées.
`avancer()` lit la grille courante et écrit dans une grille suivante : aucune cellule
calculée ne peut influencer les autres pendant la même génération. Les deux grilles
sont comparées avant le remplacement, puis le compteur augmente une seule fois.
`estTermine()` indique la stabilité ou la limite atteinte ; `estStable()` distingue
la cause de l'arrêt. Un oscillateur n'est pas confondu avec une grille stable.
Une limite zéro n'effectue aucune transition et les appels après la fin sont sans effet.
Les tests couvrent les limites 0/1/5, un bloc, le vide, l'oscillateur, les cellules
isolées et l'injection d'une autre règle. Le mode console pilote désormais ce moteur et exporte chaque génération calculée.
Le détail UML du moteur est disponible dans `diagrammes/DETAIL_JEU_ETAPE_30.pdf`.

## Exécuter en console

```bash
./bin/jeu_de_la_vie grilles/oscillateur.txt --console --iterations 5
./bin/jeu_de_la_vie_console grilles/planeur.txt --iterations 4
./bin/jeu_de_la_vie --help
```

Le mode console est choisi par défaut, avec au plus 100 transitions. La limite
peut être nulle ; elle doit être un entier positif ou nul. Les options inconnues,
répétées, contradictoires ou incomplètes sont refusées. Une erreur affiche un
message et retourne 1 ; une exécution normale et l’aide retournent 0.
`--graphique` est refusé avec un message explicite : cette vue sera intégrée plus tard.

## Charger et exporter les grilles

Le fichier contient deux dimensions positives, puis exactement une ligne par
ligne de grille et une valeur 0 ou 1 par colonne. Espaces, tabulations, CRLF et
blancs finaux sont acceptés ; une ligne courte, longue ou vide au milieu est refusée.
La limite est de 1 000 000 cellules, vérifiée avant l’allocation.

`grilles/planeur.txt` produit le dossier voisin `grilles/planeur_out/` et les fichiers
`iteration_1.txt`, `iteration_2.txt`, etc., dans le même format que l’entrée. Chaque
transition calculée est exportée, y compris la dernière stable. L’état initial
n’est pas exporté ; avec zéro transition le dossier reste vide.

Un dossier non vide, un lien symbolique ou un export existant est refusé. Déplacer
manuellement les anciens résultats avant de relancer sur la même entrée : aucune
suppression automatique de données utilisateur n’est effectuée. `make run` utilise
une copie temporaire pour éviter ces collisions et affiche le chemin des résultats.
La syntaxe CLI et le nom sans extension du dossier sont des conventions du cahier,
pas des précisions attribuées à tort à l’énoncé officiel.

`GestionFichier` ne fait que lire et écrire. `ModeConsole` pilote `Jeu` au travers
de `ModeExecution`. `Tests::verifierGrille(initiale, attendue, iterations)` compare
le résultat à une grille fournie sans modifier les entrées. Les tests de fichiers
créent un dossier temporaire qui leur appartient ; ils ne suppriment aucun dossier
du projet. Le détail UML est dans `diagrammes/DETAIL_CONSOLE_ETAPE_38.pdf` et les
corrections apportées aux travaux de Moussa dans `docs/INTEGRATION_ETAPES_31_38.md`.

## Conception prévue

Les diagrammes UML décrivent l'architecture à développer progressivement :

- Le diagramme de classes présente les classes et leurs relations.
- Le diagramme de séquence montre les échanges pendant le calcul d'une génération.
- Le diagramme d'activité décrit le déroulement du programme.

Ils sont disponibles en [PDF](diagrammes/Diagrammes_UML.pdf)
et au format [Draw.io modifiable](diagrammes/Diagrammes_UML.drawio).
