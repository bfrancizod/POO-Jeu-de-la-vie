# Validation finale du socle obligatoire — 4 décembre 2026

Branche de validation : integration/39-46-socle-final. Les tests et les corrections
déjà publiés aux étapes 31 à 38 sont conservés. Les bonus 47 à 50 ne sont pas inclus.

## Compilations et tests réellement exécutés

- make clean, make, make test et make run : réussite.
- Tests C++ : 236 vérifications, zéro échec.
- Tests CLI Python : 32 contrôles, zéro échec.
- Reconstruction graphique : PKG_CONFIG_PATH=/tmp/poo-sfml/usr/lib/pkgconfig make -B graphique,
  réussite sans avertissement du compilateur.
- Les tests et la compilation console n'incluent ni ne lient SFML.
- Le binaire complet lié à SFML fonctionne aussi en --console, avec DISPLAY et
  WAYLAND_DISPLAY vides : code 0 et deux exports corrects pour l'oscillateur.

SFML 3.1.0 a été vérifiée via pkg-config dans un préfixe temporaire, hors du système.
La bibliothèque n'est pas ajoutée au dépôt et aucune installation système n'a été
faite. Sur un poste équipé de SFML 3, make graphique utilise les flags pkg-config
habituels ; voir README. SFML 2 n'est pas prise en charge.

Versions lues pendant cette validation :
- GCC : g++ (GCC) 16.2.1 20260810
- Make : GNU Make 4.4.1
- Python : Python 3.14.10

## Fonctionnement graphique réellement vérifié

La nouvelle version a été lancée sur le vrai affichage X11. L'outil de validation
cible le PID de son propre processus : il ne contrôle pas les autres fenêtres.
Les centres des cellules sur les captures sont comparés aux véritables exports
console ; les motifs attendus sont aussi vérifiés indépendamment par les tests C++.

| Exécution | Captures de vrais états | Code de fermeture |
|---|---:|---:|
| oscillateur | 7 | 0 |
| planeur | 5 | 0 |
| bloc | 2 | 0 |
| limite_zero | 1 | 0 |
| delai_minimum | 1 | 0 |
| delai_maximum | 1 | 0 |

L'oscillateur est observé de t=0 à t=5, le planeur de t=0 à t=4 et le bloc de t=0 à
sa stabilité à t=1. Les calculs restent arrêtés à stabilité/limite. Les touches de
vitesse fonctionnent pendant la simulation et après l'arrêt. Le redimensionnement
à 600×400 conserve les cellules correctes. Échap et la fermeture de fenêtre donnent
un code de retour 0. La limite zéro conserve l'état initial. Les délais 20 et 5000 ms
restent bornés après une touche qui dépasserait ces limites.

Les captures et le journal JSON de cet essai sont conservés dans le répertoire
temporaire de validation ; ces résultats générés ne sont pas ajoutés au dépôt.
Il s'agit d'une automatisation sur une vraie fenêtre, pas d'un test sans affichage.
Aucune relecture pédagogique effectuée par le binôme n'est prétendue ici.

## Reproduire les essais manuellement

Après make graphique dans un environnement SFML 3 avec affichage disponible :

    ./bin/jeu_de_la_vie grilles/planeur.txt --graphique --iterations 4 --delai 500
    ./bin/jeu_de_la_vie grilles/oscillateur.txt --graphique --iterations 5 --delai 500
    ./bin/jeu_de_la_vie grilles/bloc.txt --graphique --iterations 100 --delai 500

Comparer l'état initial au fichier, observer l'évolution, essayer haut/bas, agrandir
et réduire la fenêtre, attendre l'état final et fermer par Échap ou la croix.
Pour la console, make run emploie une copie temporaire et indique les cinq exports.

## Documentation et limites

Les trois UML sont actualisés et leurs originaux sont conservés dans
`diagrammes/originaux/`. Les signatures et choix complémentaires sont expliqués
dans `diagrammes/MISE_A_JOUR.md`. Les détails historiques des étapes 30 et 38
restent disponibles. Les sources du moteur ne connaissent aucun mode ni SFML.

Le nombre de contrôles n'est pas un pourcentage de couverture. Non revendiqués :
bonus, Windows, SFML 2, cadence temps réel garantie, performances sur toutes les
grilles maximales et erreur physique de disque plein reproduite.
