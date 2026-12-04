# Détail UML du moteur aux étapes 27 à 30

Le diagramme complémentaire DETAIL_JEU_ETAPE_30 (Draw.io, SVG et PDF) décrit la classe Jeu effectivement implémentée à cette étape. Il précise estStable(), ajouté au contrat initial pour distinguer stabilité et limite dans les futurs modes. Les diagrammes globaux existants restent la conception cible ; aucun mode, chargement de fichier ni interface graphique n’est annoncé comme intégré par ce changement.

avancer utilise deux grilles, compare avant remplacement et incrémente une seule fois. estTermine associe stabilité et limite ; avancer est sans effet après la fin. Coût par génération : O(lignes × colonnes) en temps et en mémoire supplémentaire. Les diagrammes originaux sont préservés.
