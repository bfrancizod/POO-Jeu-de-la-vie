# Mise à jour des UML pour la finalisation

Les trois diagrammes ont été actualisés depuis les classes et méthodes réelles du socle final. Les fichiers d’origine sont conservés sans modification dans `originaux/` et dans les références du kit.

Changements : matrice `vector<vector<Cellule>>`, accesseur `Jeu::estStable()`, utilitaires de lecture et nom de sortie de `GestionFichier`, retour du chemin écrit par `sauvegarder`, constructeur et affichage réel de `ModeGraphique`. L’activité montre que les calculs s’arrêtent mais que la fenêtre reste réactive jusqu’à fermeture.

Les PDF et SVG sont produits depuis le même modèle de nœuds, textes et flèches que le Draw.io. Les signatures sont abrégées pour la lisibilité ; les responsabilités, noms et relations correspondent aux sources. Bonus 47–48 : voisinage torique, masque d’obstacles dans Cellule et Grille, conservation des obstacles sans appel à la règle. Chargement du masque avant Jeu ; affichage distinct des obstacles vivants et morts.
