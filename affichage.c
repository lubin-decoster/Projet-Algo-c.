#include <stdio.h>
#include <stdlib.h>
#include <windows.h> // Nécessaire pour les couleurs et gotoxy
#include "affichage.h"

// --- Outils internes pour la console Windows (Hors PPT mais nécessaires) ---
void gotoxy(int x, int y) {
    COORD c; c.X = x; c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}
void color(int t, int f) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (f << 4) + t);
}

// Couleurs Windows
#define NOIR 0
#define BLEU 1
#define VERT 2
#define ROUGE 4
#define VIOLET 5
#define JAUNE 14
#define BLANC 15
#define GRIS 8

/* =========================================================================
   IMPLÉMENTATION DES 7 FONCTIONS (Conforme PPT)
   ========================================================================= */

// 1. MENU
int afficherMenuPrincipal(void) { // [cite: 469]
    system("cls"); // Efface l'écran
    color(JAUNE, NOIR);
    printf("*************************************************\n");
    printf("* *\n");
    printf("* C A N D Y   C R U S H   C   (ECE ING1)      *\n");
    printf("* *\n");
    printf("*************************************************\n");
    color(BLANC, NOIR);
    printf("* *\n");
    printf("* 1. JOUER                                    *\n");
    printf("* 2. CHARGER UNE PARTIE                       *\n");
    printf("* 3. REGLES DU JEU                            *\n");
    printf("* 4. QUITTER                                  *\n");
    printf("* *\n");
    printf("*************************************************\n");
    // La lecture du choix se fait dans le module Interaction
    return 0; 
}

// 2. REGLES
void afficherRegles(void) { // [cite: 473]
    system("cls");
    color(BLANC, NOIR);
    printf("=== REGLES DU JEU ===\n\n");
    printf("- Alignez 3 items identiques pour les detruire.\n");
    printf("- Alignez 6 items pour une destruction massive !\n");
    printf("- Creez des carres ou des croix pour obtenir des BOMBES.\n");
    printf("- Remplissez le contrat avant la fin du temps ou des coups.\n\n");
    printf("Commandes : Fleches/ZQSD pour bouger, ESPACE pour selectionner.\n\n");
    system("pause");
}

// 3. INTERFACE GLOBALE
void afficherInterfaceJeu(const Partie *p, const Niveau *n) { // [cite: 477]
    // On masque le curseur clignotant pour faire plus propre
    CONSOLE_CURSOR_INFO info; info.dwSize = 100; info.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

    // On n'efface pas tout l'écran avec cls pour éviter le clignotement,
    // on redessine par dessus grâce à gotoxy.
    
    afficherInfos(n);
    afficherPlateau(n);
    
    // Zone de messages en bas
    gotoxy(0, 22);
    color(GRIS, NOIR);
    printf("Commandes: [Fleches] Deplacer | [ESPACE] Selectionner | [A] Abandonner");
}

// 4. PLATEAU (GRILLE)
void afficherPlateau(const Niveau *n) { // [cite: 483]
    int i, j;
    char visuel;
    int couleurItem;
    int offsetX = 5, offsetY = 6; // Position de la grille à l'écran

    // Affichage des indices colonnes
    gotoxy(offsetX, offsetY - 1);
    color(GRIS, NOIR);
    for(j=0; j<LARGEUR_GRILLE; j++) printf(" %2d ", j+1);

    for (i = 0; i < HAUTEUR_GRILLE; i++) {
        gotoxy(offsetX, offsetY + i);
        color(GRIS, NOIR);
        printf("%c ", 'A' + i); // Indices lignes (A, B, C...)

        for (j = 0; j < LARGEUR_GRILLE; j++) {
            recupererVisuelItem(n->grille[i][j], &visuel, &couleurItem);
            
            // Gestion visuelle du Curseur et de la Sélection
            int fond = NOIR;
            if (i == n->curseurY && j == n->curseurX) {
                fond = GRIS; // Le curseur est sur cette case
                if (n->selectionActive) fond = ROUGE; // En cours de sélection
            } 
            else if (n->selectionActive && i == n->selectionY && j == n->selectionX) {
                fond = ROUGE; // La case précédemment sélectionnée
            }

            // Dessin de la case : "| X "
            color(GRIS, NOIR); printf("|");
            color(couleurItem, fond); printf(" %c ", visuel);
        }
        color(GRIS, NOIR); printf("|");
    }
    color(BLANC, NOIR);
}

// 5. VISUEL DES ITEMS
void recupererVisuelItem(int val, char *c, int *col) { // [cite: 487]
    switch(val) {
        case 0: *c = ' '; *col = NOIR; break;   // Vide
        case 1: *c = 'F'; *col = ROUGE; break;  // Fraise
        case 2: *c = 'P'; *col = JAUNE; break;  // Pêche
        case 3: *c = 'C'; *col = VIOLET; break; // Cerise
        case 4: *c = 'O'; *col = 6; break;      // Orange (Ocre)
        case 5: *c = 'M'; *col = VERT; break;   // Melon
        
        // Extensions [cite: 620]
        case 10: *c = '#'; *col = GRIS; break;  // Mur
        case 99: *c = '@'; *col = BLANC; break; // Bombe
        
        default: *c = '?'; *col = BLANC; break;
    }
}

// 6. HUD (INFOS)
void afficherInfos(const Niveau *n) { // [cite: 491]
    gotoxy(0, 0);
    color(BLANC, NOIR);
    // Maquette slide 570
    printf("+=========================================================================+\n");
    printf("| SC: %06d | TPS: %03.0fs | COUPS: %02d | CIBLE: Fraise(%02d) Peche(%02d)   |\n", 
           n->scoreNiveau, n->tempsRestant, n->coupsRestants, n->contrat[1], n->contrat[2]);
    printf("+=========================================================================+\n");
}

// 7. FIN DE NIVEAU
void afficherEcranFinNiveau(int resultat, int score) { // [cite: 496]
    system("cls");
    gotoxy(10, 8);
    printf("**********************************");
    gotoxy(10, 9);
    if (resultat == 1) {
        color(VERT, NOIR);
        printf("* NIVEAU TERMINE !          *");
    } else if (resultat == -1) {
        color(ROUGE, NOIR);
        printf("* PERDU...              *");
    } else {
        color(JAUNE, NOIR);
        printf("* ABANDON               *");
    }
    color(BLANC, NOIR);
    gotoxy(10, 10);
    printf("**********************************");
    
    gotoxy(10, 12);
    printf("Score final du niveau : %d", score);
    
    gotoxy(10, 15);
    system("pause");
}