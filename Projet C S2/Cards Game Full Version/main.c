#include <stdio.h> // Inclusion de la bibliothèque standard pour printf, scanf, getchar
#include "jeu.h" // Inclusion de fichier d'en tete (déclare afficher_regles, jouer, afficher_scores)
#include <stdlib.h>
int main()
{
    int choix=0, quitter=0; // Variables : choix du menu et drapeau pour quitter la boucle
    while(!quitter)
    {
        printf("\n\033[1;32m=== JEU DE LA BATAILLE===\033[0m\n");
        printf("\033[1;36m1. Voir les regles\033[0m\n"); // pour accèder aux règles
        printf("\033[1;36m2. Jouer une partie\033[0m\n"); // pour commencer une partie
        printf("\033[1;36m3. Voir les scores\033[0m\n"); // pour voir les scores
        printf("\033[1;36m4. Quitter\033[0m\n"); // pour quitter les scores
        printf("Votre choix : ");
        scanf("%d",&choix);
        while(getchar()!='\n');

        switch(choix)
        // choisir selon le choix de l'utilisateur
        {
            case 1:
                afficher_regles(); //process to go the afficher_regles() function
                break;
            case 2:
                jouer(); //the game starts
                break;
            case 3:
                afficher_scores(); //enregistrement des scores+affichage seront automatiqument inclues ici
                break;
            case 4:
                quitter=1;
                printf("Au revoir !\n"); //le jeu termine
                break;
            default:
                printf("Choix invalide.\n"); //cas d'une invalidité de touche (hors les 4 cases mentionnées)
        }
        if(!quitter)
            {
                printf("\nAppuyez sur Entree pour continuer..."); //reset
                getchar();
            }
    }
    return 0;
}
