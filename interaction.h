#ifndef INTERACTION_H
#define INTERACTION_H
#include "structures.h"

// Enum pour les actions
typedef enum { AUCUNE, HAUT, BAS, GAUCHE, DROITE, SELECTION, QUITTER } Action;

/* --- LES 6 FONCTIONS DU MODULE INTERACTION --- */

[cite_start]// 1. Boucle de gestion du menu (Appelle l'affichage et attend un choix valide) [cite: 508]
int gererMenuPrincipal(void);

[cite_start]// 2. Renvoie une action (HAUT, BAS...) via le clavier [cite: 504]
int lireActionJoueur(void);

[cite_start]// 3. Demande le pseudo pour la sauvegarde [cite: 512]
void demanderPseudo(Partie *p, int tailleMax);

[cite_start]// 4. Déplace les coordonnées (x,y) du curseur [cite: 517]
void gererDeplacementCurseur(Niveau *n, int direction);

[cite_start]// 5. Gère l'état : Sélectionner <-> Désélectionner <-> Permuter [cite: 521]
void gererSelection(Niveau *n);

[cite_start]// 6. Vide le tampon clavier (sécurité) [cite: 525]
void viderBufferEntree(void);

#endif