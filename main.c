#include <stdio.h>
#include <stdlib.h>
#include <windows.h> // Pour la fonction Sleep()
#include "structures.h"
#include "moteur.h"
#include "affichage.h"
#include "interaction.h"
#include "sauvegarde.h"

int main() {
    Partie maPartie;
    Niveau monNiveau;
    int choixMenu;
    int appEnCours = 1;

    // --- BOUCLE PRINCIPALE DE L'APPLICATION ---
    while(appEnCours) {
        
        // 1. MENU PRINCIPAL (Géré par Interaction)
        choixMenu = gererMenuPrincipal();

        // CAS 4 : QUITTER
        if (choixMenu == 4) {
            appEnCours = 0;
            printf("\nFermeture du jeu...\n");
        }
        
        // CAS 3 : REGLES
        else if (choixMenu == 3) {
            afficherRegles(); // (Géré par Affichage)
        }

        // CAS 1 (JOUER) ou 2 (CHARGER)
        else if (choixMenu == 1 || choixMenu == 2) {
            
            initialiserPartie(&maPartie);
            demanderPseudo(&maPartie, 20); // (Géré par Interaction)

            // Chargement si demandé
            if (choixMenu == 2) {
                if (chargerProgression(&maPartie)) {
                    printf("\n>> Re-bonjour %s ! Reprise au Niveau %d.\n", maPartie.pseudo, maPartie.niveauAtteint);
                    Sleep(1500); // Pause pour lire
                } else {
                    printf("\n>> Aucune sauvegarde pour %s. Nouvelle partie.\n", maPartie.pseudo);
                    Sleep(1500);
                }
            }

            // --- BOUCLE DES NIVEAUX ---
            int niveauTermine = 0; // 0=En cours, 1=Gagné, -1=Perdu, -2=Abandon
            
            while (niveauTermine != -1 && niveauTermine != -2) {
                
                // Préparation du niveau
                initialiserNiveau(&monNiveau, maPartie.niveauAtteint);
                niveauTermine = 0;

                // --- BOUCLE DU JEU (Gameplay) ---
                while(niveauTermine == 0) {
                    
                    // A. AFFICHAGE
                    afficherInterfaceJeu(&maPartie, &monNiveau);

                    // B. INTERACTION
                    int action = lireActionJoueur();

                    if (action == QUITTER) {
                        niveauTermine = -2; // Code pour Abandon
                    }
                    else if (action == HAUT || action == BAS || action == GAUCHE || action == DROITE) {
                        gererDeplacementCurseur(&monNiveau, action);
                    }
                    else if (action == SELECTION) {
                        gererSelection(&monNiveau);
                    }

                    // C. MOTEUR (Temps et Vérifs)
                    gererTemps(&monNiveau);
                    niveauTermine = verifierFinNiveau(&monNiveau, &maPartie);

                    // Petit ralentissement pour ne pas surchauffer le processeur (50ms)
                    Sleep(50); 
                }

                // FIN DU NIVEAU
                if (niveauTermine != -2) {
                    afficherEcranFinNiveau(niveauTermine, monNiveau.scoreNiveau);
                    
                    if (niveauTermine == 1) {
                        // VICTOIRE : On passe au niveau suivant
                        maPartie.niveauAtteint++;
                        maPartie.scoreTotal += monNiveau.scoreNiveau;
                        sauvegarderProgression(&maPartie); // Sauvegarde auto
                    } else {
                        // DEFAITE
                        maPartie.vies--;
                        if (maPartie.vies > 0) {
                            // On lui laisse une chance, on remet niveauTermine à 0 pour relancer la boucle
                            // Mais attention, ici on sort de la boucle de niveau pour revenir au menu ou relancer
                            // Pour simplifier : Défaite = Retour Menu
                        }
                    }
                }
            }
        }
    }
    return 0;
}