# Jeu de la vie — Projet POO CESI

Binôme : Bastien FRANCIZOD et Moussa Idriss DIAKITE.

Le programme simule le jeu de la vie de Conway en C++17. Une cellule morte naît
avec trois voisines ; une cellule vivante survit avec deux ou trois voisines.
Les huit positions adjacentes sont examinées, diagonales comprises, sans
rebouclage aux bords. Toutes les cellules évoluent simultanément.

## Compiler

Prérequis : `g++` compatible C++17 et GNU Make.
Le moteur, la console et les tests métier ne dépendent pas de SFML.

```bash
make console     # bin/jeu_de_la_vie_console, sans SFML
make test        # exactement trois tests C++ : bloc, oscillateur, planeur
make             # bin/jeu_de_la_vie : graphique si SFML 3 est disponible
make graphique   # exige SFML 3 et ses fichiers pkg-config
make clean       # supprime uniquement bin/ et build/
```

La vue utilise l'API SFML 3, testée avec SFML 3.1.0. SFML 2 n'est pas prise en
charge. Vérifier la dépendance avec `pkg-config --modversion sfml-graphics`.
Les binaires console et graphique sont construits séparément. `make` recopie
le bon programme vers `bin/jeu_de_la_vie` selon la disponibilité de SFML ;
`make graphique` recopie toujours la version graphique.

## Exécuter

Depuis la racine du projet :

```bash
./bin/jeu_de_la_vie_console grilles/planeur.txt --console --iterations 4
./bin/jeu_de_la_vie grilles/oscillateur.txt --graphique --iterations 100 --delai 500
./bin/jeu_de_la_vie --help
```

Mode console par défaut, limite de 100 transitions, délai graphique de 200 ms.
`--iterations N` accepte un entier entre 0 et 2147483647. `--delai MS` est réservé
au mode graphique et accepte 20 à 5000 ms. Les modes sont mutuellement exclusifs ;
les options inconnues, répétées ou incomplètes sont refusées. Une erreur donne
un message sur `cerr` et un code de retour 1 ; le succès retourne 0.

En graphique, la grille initiale apparaît immédiatement et l'évolution démarre
automatiquement. `+` ou flèche haut accélère ; `-` ou flèche bas ralentit ;
Échap ou la fermeture de la fenêtre quitte. Le titre indique l'itération, le délai
et l'état. Après stabilité ou limite, les calculs cessent mais la dernière grille
reste visible et la fenêtre reste réactive. L'affichage s'adapte au redimensionnement.

## Fichiers et sorties

Première ligne : nombre de lignes puis nombre de colonnes. Ensuite, exactement
une ligne par ligne de grille, contenant exactement le nombre prévu de valeurs
`0` ou `1`. Les espaces, tabulations, CRLF et lignes blanches finales sont acceptés.
Les dimensions doivent être positives, avec au plus 1 000 000 cellules.

En console, `grilles/planeur.txt` produit `grilles/planeur_out/iteration_1.txt`, etc.
Chaque génération calculée est exportée, y compris la dernière stable. L'état
initial t=0 n'est pas exporté. Avec une limite zéro, le dossier reste vide.
Le format de sortie est identique à l'entrée. Un dossier non vide ou un fichier
de sortie déjà présent est refusé : aucun résultat n'est effacé automatiquement.
Déplacer les anciennes sorties avant une nouvelle exécution sur le même fichier.

`make run` utilise une copie temporaire de l'oscillateur afin de préserver les
sorties existantes. Son résumé indique où consulter les cinq générations.

La syntaxe CLI, la limite par défaut, le nom sans extension du dossier `_out`,
les noms `iteration_N.txt` et les touches sont des conventions du binôme précisées
dans le cahier ; elles ne sont pas présentées comme des exigences textuelles du CESI.

## Organisation et choix de POO

- `include/` : déclarations des classes ; `src/` : implémentations et `main`.
- `tests/` : trois tests C++ et le vérificateur de grille paramétrable.
- `grilles/` : bloc stable, oscillateur et planeur de démonstration.
- `diagrammes/` : classes, séquence et activité, en Draw.io et PDF.

`Cellule` délègue à `EtatCellule`, avec deux états immuables partagés, `EtatVivant`
et `EtatMort`. `Grille` possède ses cellules par valeur dans une matrice de `vector`.
`Jeu` possède sa grille et une règle polymorphe dans un `unique_ptr<Regle>`.
`RegleConway` calcule l'état suivant sans connaître la grille ni l'affichage.
`ModeConsole` et `ModeGraphique` pilotent le même moteur via `ModeExecution`.
`GestionFichier` s'occupe exclusivement des lectures et écritures.

Une génération lit uniquement la grille courante et écrit dans une grille
suivante. La comparaison précède le remplacement, puis le compteur augmente une
seule fois. Le calcul s'arrête sur deux grilles consécutives égales ou à la limite.
Un oscillateur n'est pas confondu avec une grille stable. Coût par génération :
O(lignes × colonnes) en temps et O(lignes × colonnes) en mémoire supplémentaire.

Les trois tests conservés sont : bloc inchangé à t=100, oscillateur vertical à
t=5 et planeur décalé à t=4. Ils construisent leurs grilles en mémoire, avec des
résultats attendus écrits à la main. Le vérificateur `Tests::verifierGrille` reste
paramétrable par une grille initiale, une grille attendue et un nombre d'itérations.
`make test` retourne un code non nul si un test échoue.

Les anciens tests détaillés ont été retirés à la demande du binôme. Ces trois cas
ne vérifient donc plus automatiquement les bonus, les fichiers incorrects ou les
arguments. Les validations antérieures restent décrites dans
`docs/VALIDATION_SOCLE.md` et `docs/VALIDATION_BONUS.md` ; la relecture actuelle
est décrite dans `docs/RELECTURE.md`.
Les étapes 39 à 46 terminent le socle obligatoire ; les suppléments UML des étapes
30 et 38 sont conservés comme détails historiques, en plus des trois diagrammes finaux.

Les bonus 47 à 49 (torique, obstacles et motifs clavier) sont disponibles. Le bonus 50, parallélisation, n’est pas réalisé.
Les deux étudiants doivent relire, exécuter et savoir expliquer tout le programme.

## Bonus 47 : grille torique

Ajouter `--torique` en console ou en graphique relie les bords opposés.
Sans cette option, le voisinage classique reste inchangé. Sur les petites
grilles, chaque voisine physique compte une seule fois ; une cellule ne se
compte jamais elle-même. Le format des fichiers 0/1 ne change pas.

Exemple : `./bin/jeu_de_la_vie grilles/planeur.txt --graphique --torique`.

## Bonus 48 : cellules obstacles

`--obstacles MASQUE` charge un second fichier au même format 0/1 et de mêmes
dimensions que la grille. Un 1 bloque la cellule correspondante dans son état
initial ; un 0 la laisse évoluer. Les obstacles vivants comptent comme voisines
vivantes. Les obstacles morts ne naissent jamais. Sans masque, rien ne change.
Les exports décrivent toujours uniquement les états 0/1 : conserver le masque
séparément pour rejouer la simulation. Les obstacles sont orange s'ils sont
vivants, bleus s'ils sont morts ; les cellules libres restent claires ou sombres.

Exemple : `./bin/jeu_de_la_vie grilles/planeur.txt --graphique --obstacles grilles/obstacles_planeur.txt`.
Ce masque de 5×10 bloque une cellule vivante et une cellule morte.
`--torique` est compatible.

## Bonus 49 : motifs au clavier

Dans la fenêtre graphique, appuyer sur `1` pour un bloc 2×2, `2` pour un
oscillateur horizontal de trois cellules, `3` pour un planeur. Les chiffres du
pavé numérique fonctionnent aussi. L'ancre est la case sous la souris, en haut
à gauche du rectangle du motif. Si la souris est hors fenêtre, l'ancre est la
case centrale de la grille. Le titre rappelle les touches ; maintenir une touche
ne répète pas la pose.

La pose ajoute les cellules vivantes du motif et conserve toutes les autres
cases. Elle est entièrement refusée si une des cellules à poser sort de la
grille ou touche un obstacle vivant ou mort. Cette règle vaut aussi en torique :
les motifs ne se replient pas sur les bords. Une pose réussie redémarre le
chronomètre et relance une grille stable, sans remettre le compteur d'itérations à zéro.
Quand la limite est atteinte, aucune pose n'est acceptée : relancer le programme
avec une limite plus grande pour continuer à expérimenter.

Pour essayer les trois motifs depuis une grille vide :

```bash
./bin/jeu_de_la_vie grilles/vide.txt --graphique --iterations 1000 --delai 500
```

La grille vide devient stable après une génération ; placer un motif relance
le calcul. Le détail des essais des bonus figure dans `docs/VALIDATION_BONUS.md`.
