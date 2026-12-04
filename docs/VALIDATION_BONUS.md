# Validation des bonus 47 à 49 — 4 décembre 2026

Branche : `integration/47-49-bonus`, construite depuis le socle `b91e8d4`.
Le bonus 50 (parallélisation) est exclu. Les calculs restent séquentiels.
Les résultats historiques du socle restent dans `VALIDATION_SOCLE.md`.

## Compilations et tests

Chaque bonus a été compilé et testé avant son commit :

| Étape | Contrôles C++ | Contrôles CLI | Résultat |
|---|---:|---:|---|
| 47 — torique | 247 | 35 | zéro échec |
| 48 — obstacles | 261 | 45 | zéro échec |
| 49 — motifs | 285 | 45 | zéro échec |

Commandes : `make test` pour les tests métier et les processus console ;
`PKG_CONFIG_PATH=/tmp/poo-sfml/usr/lib/pkgconfig make -B graphique` pour
la compilation SFML 3.1.0 disponible dans le préfixe temporaire de validation.
Aucun avertissement du compilateur. Aucune dépendance SFML dans les tests métier.
Le préfixe temporaire et ses bibliothèques ne sont pas livrés dans le dépôt ;
sur un poste équipé, utiliser simplement `make graphique`.

Les attentes des tests métier sont écrites à la main : bloc aux quatre coins,
voisines distinctes sur grilles 1×1, 1×2, 2×1 et 2×2, invariance loin des bords,
obstacles fixes et influence sur le voisinage, masque de mauvaise taille,
poses exactes, évolution après pose, compteur conservé, refus sans mutation.
Les tests CLI vérifient les options répétées ou incomplètes, le chargement du
masque, les sorties exactes, le format binaire et la préservation des sources.
Un premier cas de test de motifs a été corrigé : les motifs devaient être assez
éloignés pour que l'attente de leur évolution indépendante soit pertinente.

## Essais graphiques réellement exécutés

SFML a été lancé sur le véritable affichage X11. L'outil de contrôle identifie
le PID de la fenêtre qu'il a créée ; les actions ne ciblent pas les autres fenêtres.
Les captures vérifient les centres des cellules, selon des coordonnées et couleurs
attendues, puis chaque processus est fermé normalement avec un code de retour 0.

| Scénario | Captures | Vérifications |
|---|---:|---|
| torique | 2 | t=0 puis bloc stable autour des quatre coins à t=2 |
| obstacles | 3 | orange vivant, bleu mort, stabilité, redimensionnement |
| bloc puis oscillateur | 4 | touches 1/2, reprise, évolution, refus après limite |
| planeur | 2 | touche 3, coordonnées après redimensionnement, évolution |
| refus et ancre centrale | 3 | obstacle, bord torique, souris hors fenêtre, pavé numérique |

Total : cinq exécutions et quatorze captures vérifiées. Les journaux JSON et
captures sont conservés dans les dossiers temporaires de validation, hors Git.
Un premier lancement du test clavier utilisait encore le binaire précédent :
il a expiré sans valider le scénario ; le binaire a ensuite été reconstruit et
les trois scénarios clavier ont tous réussi.
Pendant une répétition du scénario torique, deux captures montraient encore
l'image initiale malgré le titre final. Un exécutable temporaire de diagnostic
a confirmé la bonne cellule dans le moteur, puis le binaire normal a réussi.
L'outil de capture attend désormais les pixels attendus pendant au maximum trois
secondes, en plus du titre : une divergence persistante reste un échec.
Ces essais automatisés sur de vraies
fenêtres ne remplacent pas la prise en main et la relecture du code par le binôme.

## Choix et limites documentés

- Torique : voisines physiques distinctes, sans compter la cellule elle-même.
- Obstacles : masque séparé, état 0/1 conservé dans les exports ; le masque
  doit être fourni à nouveau pour rejouer les sorties avec leurs obstacles.
- Placement : ajoute des vivantes, conserve les autres cases, ne replie pas un
  motif au bord torique. Refuse si une cellule à poser touche un obstacle.
- Une pose réussie redémarre le chronomètre, remet stable à faux et conserve
  le compteur ; aucune pose après la limite.
- Les trois UML (Draw.io, SVG et PDF) suivent ces ajouts ; originaux conservés.
- SFML 2, Windows, calcul parallèle et gains de performance ne sont pas revendiqués.

Les deux nouveaux exemples ont également été exécutés sur des copies temporaires :
la grille vide produit un état stable identique ; le planeur torique avec masque
produit trois exports qui conservent les deux états obstacles attendus.

Exemples reproductibles : consulter les commandes des bonus dans le README,
avec `grilles/vide.txt` pour poser les motifs et `grilles/obstacles_planeur.txt`
comme masque de l'exemple `grilles/planeur.txt`.
