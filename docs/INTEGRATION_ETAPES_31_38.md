# Intégration des étapes 31 à 38

Ce lot conserve les cinq commits de Moussa pour les étapes 31 à 35 : 2a6d3c6,
29c314d, 75b2aaa, 2235930 et d16ec20. Les conflits du Makefile et des tests ont été
résolus en conservant les tests du moteur déjà présents sur main et en réunissant
les tests de fichiers dans tests/tests_fichiers.cpp.

Corrections motivées par le cahier : lecture de la matrice ligne par ligne ; refus
des sorties non vides et des liens symboliques ; aucun écrasement ; noms
iteration_N.txt ; N strictement positif ; contrôle de la fermeture du flux.
Les attentes de tests ont été adaptées à ce contrat et des régressions vérifient
les collisions, les fichiers irréguliers et les sorties préservées. Les noms fixes
hérités des tests restent à l’intérieur d’un répertoire temporaire dédié.

ModeExecution reste une interface minimale avec executer(Jeu&) et un destructeur
virtuel. Le délai et les événements graphiques ne sont pas imposés à la console.
Leur ancienne implémentation commune a été retirée ; le mode graphique viendra
aux étapes 41 à 45. Un vrai appel au moteur via un mode dérivé de test vérifie
le polymorphisme et la destruction.

Le lot ajoute ModeConsole, les arguments du programme, les grilles d’exemple et le
vérificateur paramétrable Tests. Le programme peut donc exécuter une simulation et
exporter les générations en console. La demande graphique est explicitement refusée.
Le supplément de tests des étapes 39–40 et l’interface SFML ne sont pas intégrés ici.

Validation réelle : make clean, make, make test et make run réussissent ;
228 vérifications C++ et 26 contrôles CLI, sans échec. La démonstration produit
cinq fichiers pour l’oscillateur. Aucun test visuel graphique n’est revendiqué
pour cette version console. Les tests initiaux de Moussa restent consultables
dans ses commits d’origine, sans réécriture de leur historique.
