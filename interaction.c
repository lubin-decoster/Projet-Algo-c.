#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
#include <math.h>
#include "interaction.h"
#include "moteur.h"
#include "affichage.h" // Nécessaire pour appeler afficherMenuPrincipal selon le Graphe (Slide 553)

/* =========================================================================
   1. GESTION MENU (La fonction manquante)
   ========================================================================= */
int gererMenuPrincipal(void) {
    int choix = 0;
    
    // Boucle de sécurité : on redemande tant que ce n'est pas 1, 2, 3 ou 4
    do {
        // On demande au module Affichage de dessiner le menu
        // (Note: assurez-vous que votre afficherMenuPrincipal dans affichage.c 
        // fait juste des printf ou qu'on utilise sa valeur de retour correctement)
        afficherMenuPrincipal(); 
        
        printf("\nVotre choix : ");
        if (scanf("%d", &choix) != 1) {
            // Si l'utilisateur tape des lettres au lieu de chiffres
            viderBufferEntree(); 
            choix = 0;
        }
    } while (choix < 1 || choix > 4);

    return choix;
}

/* =========================================================================
   2. LECTURE ACTION JEU
   ========================================================================= */
int lireActionJoueur(void) {
    if (_kbhit()) {
        int key = _getch();
        if (key == 224 || key == 0) {
            key = _getch();
            switch(key) {
                case 72: return HAUT;
                case 80: return BAS;
                case 75: return GAUCHE;
                case 77: return DROITE;
            }
        }
        switch(key) {
            case 'z': case 'Z': return HAUT;
            case 's': case 'S': return BAS;
            case 'q': case 'Q': return GAUCHE;
            case 'd': case 'D': return DROITE;
            case ' ': return SELECTION;
            case 'a': case 'A': return QUITTER;
            case 27: return QUITTER; // Echap
        }
    }
    return AUCUNE;
}

/* =========================================================================
   3. PSEUDO
   ========================================================================= */
void demanderPseudo(Partie *p, int tailleMax) {
    printf("\nEntrez votre pseudo : ");
    viderBufferEntree();
    fgets(p->pseudo, tailleMax, stdin);
    p->pseudo[strcspn(p->pseudo, "\n")] = 0;
}

/* =========================================================================
   4. DEPLACEMENT CURSEUR
   ========================================================================= */
void gererDeplacementCurseur(Niveau *n, int direction) {
    switch(direction) {
        case HAUT:   if (n->curseurY > 0) n->curseurY--; break;
        case BAS:    if (n->curseurY < HAUTEUR_GRILLE - 1) n->curseurY++; break;
        case GAUCHE: if (n->curseurX > 0) n->curseurX--; break;
        case DROITE: if (n->curseurX < LARGEUR_GRILLE - 1) n->curseurX++; break;
    }
}

/* =========================================================================
   5. SELECTION
   ========================================================================= */
void gererSelection(Niveau *n) {
    if (n->selectionActive == 0) {
        if (estInteractif(n->grille[n->curseurY][n->curseurX])) {
            n->selectionActive = 1;
            n->selectionX = n->curseurX;
            n->selectionY = n->curseurY;
        }
    } else {
        if (n->curseurX == n->selectionX && n->curseurY == n->selectionY) {
            n->selectionActive = 0; // Annulation
        } else {
            // Tentative d'échange
            int dx = abs(n->curseurX - n->selectionX);
            int dy = abs(n->curseurY - n->selectionY);
            
            if (dx + dy == 1) {
                if (permuterItems(n, n->selectionX, n->selectionY, n->curseurX, n->curseurY)) {
                    n->coupsRestants--;
                }
                n->selectionActive = 0;
            } else {
                // Déplacement de la sélection
                if (estInteractif(n->grille[n->curseurY][n->curseurX])) {
                    n->selectionX = n->curseurX;
                    n->selectionY = n->curseurY;
                } else {
                    n->selectionActive = 0;
                }
            }
        }
    }
}

/* =========================================================================
   6. VIDER BUFFER
   ========================================================================= */
void viderBufferEntree(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}