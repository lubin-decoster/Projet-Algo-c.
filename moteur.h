#ifndef MOTEUR_H
#define MOTEUR_H

#include "structures.h"

// Définitions des constantes
#define VIDE 0
#define FRAISE 1
#define PECHE 2
#define CERISE 3
#define ORANGE 4
#define MELON 5
// Extensions
#define MUR 10   
#define BOMBE 99 

/* --- INITIALISATION --- */
void initialiserPartie(Partie *p);
void initialiserNiveau(Niveau *n, int niv);
void initialiserExtensions(Niveau *n, int niv);
void genererGrille(Niveau *n);

/* --- PHYSIQUE --- */
void comblerTrous(Niveau *n);
void appliquerGravite(Niveau *n);

/* --- LOGIQUE DE JEU --- */
// Tente un échange
int permuterItems(Niveau *n, int x1, int y1, int x2, int y2);

// Fonction chapeau
int detecterEtTraiterMatches(Niveau *n);

// Vérifie les figures (Ligne, Croix, Carré)
int verifierFigureSpeciale(Niveau *n, int x, int y);

// Applique la destruction (ATTENTION : Version 4 arguments correspondant à ton .c)
void appliquerSuppression(Niveau *n, int typeFigure, int x, int y);

// Gère les bonus (Bombe)
void gererEffetBonus(Niveau *n, int x, int y);

// Vérifie si c'est un mur
int estInteractif(int item);

/* --- SCORES ET ETATS --- */
void calculerScore(Niveau *n, int typeFigure);
void gererTemps(Niveau *n);
int verifierFinNiveau(Niveau *n, Partie *p);

// Utilitaire
int estDansGrille(int x, int y);

#endif