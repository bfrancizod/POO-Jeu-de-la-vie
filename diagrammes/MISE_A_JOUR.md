# Mise à jour des UML pour la finalisation

Les trois diagrammes ont été actualisés depuis les classes et méthodes réelles du socle final. Les fichiers d’origine sont conservés sans modification dans `originaux/` et dans les références du kit.

Changements : matrice `vector<vector<Cellule>>`, accesseur `Jeu::estStable()`, utilitaires de lecture et nom de sortie de `GestionFichier`, retour du chemin écrit par `sauvegarder`, constructeur et affichage réel de `ModeGraphique`. L’activité montre que les calculs s’arrêtent mais que la fenêtre reste réactive jusqu’à fermeture.

Les PDF et SVG sont produits depuis le même modèle de nœuds, textes et flèches que le Draw.io. Les signatures sont abrégées pour la lisibilité ; les responsabilités, noms et relations correspondent aux sources. Bonus 47–49 : voisinage torique, masque d’obstacles et placement de motifs. Les événements transmettent les coordonnées au moteur ; la pose est validée avant toute modification. Une pose réussie remet stable à faux et relance le délai, sans changer le compteur. Une pose refusée conserve tout. Aucun calcul parallèle (bonus 50).

Relecture du 4 décembre : les signatures publiques et relations restent
inchangées. Le vérificateur `Tests` est conservé ; seuls les cas de tests ont
été réduits à bloc, oscillateur et planeur. Les modifications internes de lecture
et de compilation n'ajoutent aucune classe ni responsabilité aux diagrammes.
