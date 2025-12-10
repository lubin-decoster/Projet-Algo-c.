#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sauvegarde.h"

// Nom du fichier physique sur le disque
#define NOM_FICHIER "sauvegarde.txt"

/* =========================================================================
   IMPLÉMENTATION DES 3 FONCTIONS
   ========================================================================= */

// 1. VERIFICATION
[cite_start]int verifierPseudoExistant(Partie *p) { // [cite: 534]
    FILE *fichier = fopen(NOM_FICHIER, "r");
    if (fichier == NULL) return 0; // Pas de fichier = pas de joueur

    char tempPseudo[50];
    int niv, vies, score;
    int trouve = 0;

    // On parcourt tout le fichier
    while (fscanf(fichier, "%s %d %d %d", tempPseudo, &niv, &vies, &score) == 4) {
        if (strcmp(tempPseudo, p->pseudo) == 0) {
            trouve = 1;
            // On continue de lire au cas où il y aurait plusieurs entrées, 
            // mais savoir qu'il existe au moins une fois suffit.
        }
    }
    fclose(fichier);
    return trouve;
}

// 2. SAUVEGARDE
[cite_start]int sauvegarderProgression(Partie *p) { // [cite: 537]
    // Ouverture en mode "a" (append/ajout) pour écrire à la suite sans effacer le reste
    FILE *fichier = fopen(NOM_FICHIER, "a");
    if (fichier == NULL) {
        perror("Erreur ouverture fichier sauvegarde"); [cite_start]// [cite: 540]
        return 0;
    }

    // Format : PSEUDO NIVEAU VIES SCORE
    fprintf(fichier, "%s %d %d %d\n", p->pseudo, p->niveauAtteint, p->vies, p->scoreTotal);

    fclose(fichier);
    return 1;
}

// 3. CHARGEMENT
[cite_start]int chargerProgression(Partie *p) { // [cite: 543]
    FILE *fichier = fopen(NOM_FICHIER, "r");
    if (fichier == NULL) return 0;

    char tempPseudo[50];
    int tempNiv, tempVies, tempScore;
    int trouve = 0;

    // On lit le fichier ligne par ligne jusqu'à la fin
    while (fscanf(fichier, "%s %d %d %d", tempPseudo, &tempNiv, &tempVies, &tempScore) == 4) {
        // Si le pseudo correspond
        if (strcmp(tempPseudo, p->pseudo) == 0) {
            [cite_start]// On met à jour les données [cite: 545]
            p->niveauAtteint = tempNiv;
            p->vies = tempVies;
            p->scoreTotal = tempScore;
            trouve = 1; 
            // Astuce : On ne s'arrête pas (break). On continue jusqu'à la fin du fichier.
            // Comme ça, si le joueur a sauvegardé 10 fois, on charge bien la DERNIÈRE version.
        }
    }
    
    fclose(fichier);
    return trouve;
}