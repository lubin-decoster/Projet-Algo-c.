#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "moteur.h"
#include "structures.h"

int estDansGrille(int x, int y) {
    return (x >= 0 && x < LARGEUR_GRILLE && y >= 0 && y < HAUTEUR_GRILLE);
}

/* =========================================================================
   1. INITIALISATION
   ========================================================================= */

void initialiserPartie(Partie *p) { // [cite: 114]
    p->vies = 3;
    p->niveauAtteint = 1;
    p->scoreTotal = 0;
    srand((unsigned int)time(NULL));
}

void initialiserNiveau(Niveau *n, int niv) { // [cite: 118]
    n->scoreNiveau = 0;
    n->coupsRestants = 15 + (niv * 5);
    n->tempsRestant = 60.0 + (niv * 10);
    n->curseurX = 0; n->curseurY = 0;
    n->selectionActive = 0; n->selectionX = -1; n->selectionY = -1;

    for(int i=0; i<NB_TYPES_ITEMS; i++) n->contrat[i] = 0;
    
    // Contrats selon niveau
    if (niv == 1) { n->contrat[FRAISE] = 10; n->contrat[PECHE] = 10; } 
    else { n->contrat[FRAISE] = 10 + niv; n->contrat[PECHE] = 10 + niv; }

    genererGrille(n);
    if (niv > 1) initialiserExtensions(n, niv);
}

void initialiserExtensions(Niveau *n, int niv) { // [cite: 121]
    int nbMurs = niv;
    for(int k=0; k<nbMurs; k++) {
        n->grille[rand()%HAUTEUR_GRILLE][rand()%LARGEUR_GRILLE] = MUR;
    }
}

void genererGrille(Niveau *n) { // [cite: 124]
    int i, j, item, matchPossible;
    for (i = 0; i < HAUTEUR_GRILLE; i++) {
        for (j = 0; j < LARGEUR_GRILLE; j++) {
            do {
                matchPossible = 0;
                item = (rand() % 5) + 1;
                if (j >= 2 && n->grille[i][j-1] == item && n->grille[i][j-2] == item) matchPossible = 1;
                if (i >= 2 && n->grille[i-1][j] == item && n->grille[i-2][j] == item) matchPossible = 1;
            } while(matchPossible);
            n->grille[i][j] = item;
        }
    }
}

/* =========================================================================
   2. PHYSIQUE
   ========================================================================= */

void appliquerGravite(Niveau *n) { // [cite: 131]
    int i, j, k;
    for (j = 0; j < LARGEUR_GRILLE; j++) {
        for (i = HAUTEUR_GRILLE - 1; i >= 0; i--) {
            if (n->grille[i][j] == VIDE) {
                for (k = i - 1; k >= 0; k--) {
                    if (n->grille[k][j] != VIDE && n->grille[k][j] != MUR) {
                        n->grille[i][j] = n->grille[k][j];
                        n->grille[k][j] = VIDE;
                        break;
                    }
                    if (n->grille[k][j] == MUR) break;
                }
            }
        }
    }
}

void comblerTrous(Niveau *n) { // [cite: 128]
    for (int j = 0; j < LARGEUR_GRILLE; j++) {
        for (int i = 0; i < HAUTEUR_GRILLE; i++) {
            if (n->grille[i][j] == VIDE) {
                n->grille[i][j] = (rand() % 5) + 1;
            }
            if (n->grille[i][j] == MUR) break;
        }
    }
}

/* =========================================================================
   3. LOGIQUE DE JEU DETALLEE (Respect strict du découpage)
   ========================================================================= */

// Fonction "Chapeau" [cite: 138]
// Version corrigée et sécurisée
int detecterEtTraiterMatches(Niveau *n) {
    int matriceMarquage[HAUTEUR_GRILLE][LARGEUR_GRILLE] = {0};
    int matchGlobal = 0;
    int i, j;

    // 1. Détection (On note tout ce qui doit exploser)
    for(i=0; i<HAUTEUR_GRILLE; i++) {
        for(j=0; j<LARGEUR_GRILLE; j++) {
            int fig = verifierFigureSpeciale(n, j, i);
            if (fig > 0) {
                matriceMarquage[i][j] = fig;
                matchGlobal = 1;
            }
        }
    }

    // 2. Destruction (On applique)
    if (matchGlobal) {
        for(i=0; i<HAUTEUR_GRILLE; i++) {
            for(j=0; j<LARGEUR_GRILLE; j++) {
                if (matriceMarquage[i][j] > 0) {
                    int typeItem = n->grille[i][j];
                    
                    // SECURITE : Si la case est déjà vide (à cause d'une explosion précédente), on passe
                    if (typeItem == VIDE) continue; 

                    // Cas Ligne de 6 (Code 4) : Destruction massive
                    if (matriceMarquage[i][j] == 4) { 
                        appliquerSuppression(n, 1, typeItem); 
                    }
                    // Cas Standard
                    else {
                        // Mise à jour contrat
                        if (typeItem < NB_TYPES_ITEMS && n->contrat[typeItem] > 0) 
                            n->contrat[typeItem]--;
                        
                        // Effet Bombe
                        if (matriceMarquage[i][j] == 3) gererEffetBonus(n, j, i);

                        n->grille[i][j] = VIDE;
                        calculerScore(n, matriceMarquage[i][j]);
                    }
                }
            }
        }
    }
    return matchGlobal;
}

// Vérifie alignement ou figure spéciale 
// Retourne: 0 (rien), 1 (partie d'un match 3), 2 (partie d'un carré/croix/bonus)
int verifierFigureSpeciale(Niveau *n, int x, int y) {
    int type = n->grille[y][x];
    if (type == VIDE || type == MUR) return 0;
    
    // Cas spécial Bombe
    if (type == BOMBE) return 3; // Code arbitraire pour dire "C'est une bombe active"

    // Vérification Horizontale
    int h = 1;
    // Regarde à gauche
    if (estDansGrille(x-1, y) && n->grille[y][x-1] == type) {
        h++;
        if (estDansGrille(x-2, y) && n->grille[y][x-2] == type) h++;
    }
    // Regarde à droite
    if (estDansGrille(x+1, y) && n->grille[y][x+1] == type) {
        h++;
        if (estDansGrille(x+2, y) && n->grille[y][x+2] == type) h++;
    }

    // Vérification Verticale
    int v = 1;
    if (estDansGrille(x, y-1) && n->grille[y-1][x] == type) v++; // Haut
    if (estDansGrille(x, y+1) && n->grille[y+1][x] == type) v++; // Bas

    // Détection Carré (Extension)
    int carre = 0;
    if (estDansGrille(x+1, y+1) && n->grille[y][x+1]==type && n->grille[y+1][x]==type && n->grille[y+1][x+1]==type) carre=1;

    // Priorités selon le slide 141 (Croix/Carré > Ligne 3)
    if (h >= 3 && v >= 3) return 2; // Croix (Intersection)
    if (carre) return 2;            // Carré
    if (h >= 3 || v >= 3) return 1; // Match simple

    return 0;
}

// Applique la règle de destruction 
void appliquerSuppression(Niveau *n, int typeFigure, int x, int y) {
    int typeItem = n->grille[y][x];
    
    // Si c'est un item normal, on met à jour le contrat
    if (typeItem < NB_TYPES_ITEMS && n->contrat[typeItem] > 0) {
        n->contrat[typeItem]--;
    }

    // Si la figure détectée était complexe (ex: Bombe ou Croix), on appelle l'effet bonus
    if (typeFigure == 3 || typeItem == BOMBE) {
        gererEffetBonus(n, x, y); // 
    }

    // Destruction standard
    n->grille[y][x] = VIDE; 
}

// Applique l'effet d'une extension détruite 
void gererEffetBonus(Niveau *n, int x, int y) {
    // Exemple : Explosion d'une bombe (carré 3x3 autour)
    // "Une explosion détruit toutes les cases adjacentes" [cite: 321]
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int nx = x + dx;
            int ny = y + dy;
            if (estDansGrille(nx, ny) && n->grille[ny][nx] != MUR) {
                n->grille[ny][nx] = VIDE; 
                // Note: on pourrait rappeler calculerScore ici pour les items explosés
            }
        }
    }
}

void calculerScore(Niveau *n, int typeFigure) { // [cite: 144]
    // Points simples ou doublés selon la figure
    if (typeFigure == 2) n->scoreNiveau += 50; // Figure spéciale
    else n->scoreNiveau += 10;                 // Match simple
}

int estInteractif(int item) { // [cite: 162]
    return (item != MUR && item != VIDE);
}

// Tente un échange [cite: 134]
int permuterItems(Niveau *n, int x1, int y1, int x2, int y2) {
    if (!estDansGrille(x1, y1) || !estDansGrille(x2, y2)) return 0;
    if (n->grille[y1][x1] == MUR || n->grille[y2][x2] == MUR) return 0;

    // Echange
    int temp = n->grille[y1][x1];
    n->grille[y1][x1] = n->grille[y2][x2];
    n->grille[y2][x2] = temp;

    // Vérification
    if (detecterEtTraiterMatches(n)) {
        // Boucle de stabilisation (Combos)
        int stable = 0;
        while (!stable) {
            appliquerGravite(n);
            comblerTrous(n);
            if (!detecterEtTraiterMatches(n)) stable = 1;
        }
        return 1;
    } else {
        // Annulation
        temp = n->grille[y1][x1];
        n->grille[y1][x1] = n->grille[y2][x2];
        n->grille[y2][x2] = temp;
        return 0;
    }
}

/* =========================================================================
   4. TEMPS ET ETAT
   ========================================================================= */

void gererTemps(Niveau *n) { // [cite: 150]
    if (n->tempsRestant > 0) n->tempsRestant -= 0.1;
}

int verifierFinNiveau(Niveau *n, Partie *p) { // [cite: 153]
    int victoire = 1;
    for (int i=1; i<NB_TYPES_ITEMS; i++) {
        if (n->contrat[i] > 0) { victoire = 0; break; }
    }
    if (victoire) return 1;
    if (n->coupsRestants <= 0 || n->tempsRestant <= 0) return -1;
    return 0;
}