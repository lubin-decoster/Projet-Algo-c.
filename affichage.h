#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "structures.h"

// --- LES 7 FONCTIONS DU MODULE AFFICHAGE (PPT Slides 469-499) ---

// 1. Affiche les options du menu (Jouer, Règles...)
// Slide 472 : E: Aucune / S: int (Choix) -> Note: Le choix est lu dans Interaction, ici on affiche juste
int afficherMenuPrincipal(void);

// 2. Affiche le texte des règles
// Slide 476 : E: Aucune / S: Aucune
void afficherRegles(void);

// 3. Affiche l'écran complet (Cadre + Plateau + Infos)
// Slide 481 : E: const Partie *p, const Niveau *n / S: Aucune
void afficherInterfaceJeu(const Partie *p, const Niveau *n);

// 4. Affiche la grille (Boucle sur les items)
// Slide 486 : E: const Niveau *n / S: Aucune
void afficherPlateau(const Niveau *n);

// 5. Transforme une valeur (int) en caractère et couleur
// Slide 490 : E: int val, char *c, int *col / S: Aucune
void recupererVisuelItem(int val, char *c, int *col);

// 6. Affiche le HUD (Score, Vies, Temps...)
// Slide 495 : E: const Niveau *n / S: Aucune
void afficherInfos(const Niveau *n);

// 7. Affiche l'écran de fin (Gagné/Perdu)
// Slide 499 : E: int resultat, int score / S: Aucune
void afficherEcranFinNiveau(int resultat, int score);

#endif