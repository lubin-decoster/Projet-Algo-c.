# Projet-Algo-c.
Projet collaboratif en langage C développé dans un cadre pédagogique (ECE Paris).
Cette application implémente un jeu type match-3, organisée de façon modulaire :
- ‘main.c‘ : interface utilisateur (menu et affichage)
-  main.c
- moteur.h
- affichage.h
- interaction.h
- sauvegarde.h
## Fonctionnalités

## Structure du projet
calculatrice-c/
|-- main.c
|-- moteur.h
|-- affichage.h
|-- interaction.h
|-- sauvegarde.h
|-- tests.c
|-- .gitignore
|-- README.md
## Compilation et exécution
### 1. Compiler la calculatrice
gcc main.c calculs.c -o calculatrice
./calculatrice
### 2. Compiler et exécuter les tests
Les tests automatisés vérifient la validité de chaque fonction de calcul via ‘assert()‘.
gcc tests.c calculs.c -o tests
./tests
Si tous les tests réussissent, le programme affichera :
Tous les tests ont réussi.
En cas d’erreur, l’exécution s’arrêtera immédiatement, indiquant quel test a échoué.
## A propos de ‘tests.c‘
Le fichier ‘tests.c‘ contient un ensemble de tests unitaires. Ils permettent de vérifier automatiquement que
,→ les fonctions :

retournent bien les résultats attendus.
Ces tests garantissent la **fiabilité** et la **stabilité** du code tout au long du développement
,→ collaboratif.
> Recommandation : exécuter les tests après toute modification du code.
## Équipe
- Paul : Responsable du Module Interaction et du Menu. Gestion des saisies clavier, déplacements du curseur, et navigation dans les menus (Jouer, Règles, Quitter). Il gère aussi la boucle principale du main

- Lubin : Responsable du Module Moteur. Implémentation des algorithmes de base : génération de grille, permutation, et surtout la détection des matchs. Garant de la conformité avec la conception détaillée.

- Etienne : Responsable du Module Sauvegarde et des Extensions. Il gère la lecture/écriture des fichiers .txt. Il aide Lubin sur le moteur pour coder la gravité et les effets spéciaux (Bombes, Murs).

- Maxence :Responsable du Module Affichage. Gestion de la console, couleurs, dessin de la      grille 12x12, affichage du HUD (Score, Vies, Contrat). Il s'assure que le jeu est beau et lisible
## Objectifs pédagogiques
- Utiliser Git et GitHub dans un vrai workflow collaboratif
- Organiser un projet C modulaire
- Mettre en place des tests unitaires
- Travailler avec branches, pull requests et validation de code
## Dépendances
- Un compilateur C (GCC ou Clang)