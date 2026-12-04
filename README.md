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

En cours de développement.

## Compiler et lancer la version actuelle

Prérequis : un compilateur `g++` compatible C++17 et l'outil `make`.
Depuis la racine du projet :

```bash
make
make run
make test
make clean
```

- `make` compile les fichiers sources et crée l'exécutable `bin/jeu_de_la_vie`.
- `make run` compile si nécessaire, puis lance le programme.
- `make test` vérifie les états, les cellules, les grilles, Conway, l'initialisation et l'évolution du jeu.
- `make clean` supprime uniquement les dossiers de compilation `bin/` et `build/`.

Cette première version affiche un message d'accueil. Elle ne nécessite pas SFML.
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
isolées et l'injection d'une autre règle. Le programme principal affiche toujours
un message d'accueil : les modes d'exécution seront intégrés dans les étapes suivantes.
Le détail UML du moteur est disponible dans `diagrammes/DETAIL_JEU_ETAPE_30.pdf`.

## Conception prévue

Les diagrammes UML décrivent l'architecture à développer progressivement :

- Le diagramme de classes présente les classes et leurs relations.
- Le diagramme de séquence montre les échanges pendant le calcul d'une génération.
- Le diagramme d'activité décrit le déroulement du programme.

Ils sont disponibles en [PDF](diagrammes/Diagrammes_UML.pdf)
et au format [Draw.io modifiable](diagrammes/Diagrammes_UML.drawio).
