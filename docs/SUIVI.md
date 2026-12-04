# Suivi du projet

- Étapes 01–30 : socle Git, conception, états, cellules, grille, règles et moteur.
- Étapes 31–38 : travaux de Moussa intégrés avec corrections, console, CLI et
  vérificateur de grille ; fusion 17043fe, 228 contrôles C++ et 26 CLI à ce stade.
- Étapes 39–46 : motifs paramétrables complétés, régression planeur et exports,
  interface SFML 3, événements et cadence non bloquante, mise à jour des UML et
  validation du socle. 236 contrôles C++ et 32 CLI réussis, six exécutions graphiques
  réelles terminées normalement. Voir VALIDATION_SOCLE.md pour les commandes,
  résultats et limites. Ce lot est publié sur integration/39-46-socle-final puis main.
- Étape 47 : voisinage torique, option CLI, conservation entre générations,
  dédoublonnage des petites grilles. 247 vérifications C++ et 35 CLI réussies.
- Étape 48 : masque facultatif, obstacles vivants/morts fixes, couleurs distinctes.
  261 vérifications C++ et 45 CLI réussies ; compilation graphique SFML 3.1.
  Deux exécutions graphiques réelles : torique et obstacles, cinq captures
  vérifiées, couleurs conservées après stabilité et redimensionnement.
- Étape 49 : placement bloc/oscillateur/planeur au clavier et à la souris,
  validation complète avant mutation, reprise depuis stabilité et limite conservée.
  285 vérifications C++ et 45 CLI réussies ; compilation graphique SFML 3.1.
  Trois exécutions graphiques réelles, neuf captures vérifiées : motifs, reprise,
  évolution, redimensionnement, refus, ancre centrale et pavé numérique.
- Étape 50 : parallélisation non réalisée, exclue à la demande du binôme.

Le code et les commentaires doivent encore être relus et maîtrisés par les deux
étudiants avant la soutenance ; les validations automatiques ne remplacent pas
leur contribution et leur compréhension.

## Relecture et simplification

À la demande du binôme, la suite conserve uniquement trois tests de motifs,
avec le vérificateur paramétrable. Correction de la sélection du binaire SFML
et des dimensions non séparées, lecture des entiers simplifiée, blocs explicites.
Les anciennes validations ont été rejouées avant leur retrait. Les résultats
courants, les essais ponctuels et leurs limites figurent dans `RELECTURE.md`.
