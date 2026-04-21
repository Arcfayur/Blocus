# SAE11_2024

*Ce projet n'est pas exécutable sans [cette bibliothèque graphique](https://iut-fbleau.fr/sitebp/doc/doc_bib_graphique/index.php).*

## Exécution du programme

La compilation s'effectue à l'aide de la commande `make`.
Pour lancer le programme : 
```
make run
```

## Description 

Ce projet a été réalisé dans le cadre d'une situation d'apprentissage et d'évaluation (SAé) en première année de BUT Informatique.
Celui-ci permet à un ou deux utilisateurs de jouer au jeu du Blocus.

Chaque joueur place leur personnage dans une grille, chacun leur tour. 
A chaque tour suivant, le joueur déplace son personnage d'une case parmi les cases adjacentes à sa position actuelle, avant de poser une croix n'importe où sur la grille (sauf case occupée).

Chaque joueur cherche à empêcher son vis-à-vis de se déplacer, jusqu'à ce qu'aucun déplacement ne lui soit possible.

Si un joueur ne peut se déplacer car toutes ses cases voisines sont occupées, il perd.

## Fonctionalités

- La taille de la grille peut être choisie par les joueurs en début de partie (de 3 à 9)
- Un menu de fin indique le résultat de la partie
- Un joueur peut jouer seul contre un ordinateur. Celui-ci effectue des coups aléatoirement.
  
