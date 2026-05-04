#include "jeu.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void afficher_regles()
{

    //la necessité des regles pour que l'user comprend le concept du jet meme s'il est intermediaire / pro
    printf("\n--- REGLES DU JEU ---\n");
    printf("Chaque joueur tire une carte.\n");
    printf("Le plus fort gagne les deux cartes.\n");
    printf("En cas d'egalite, c'est la bataille :\n");
    printf("-> Chaque joueur pose une carte cachee et une carte visible.\n");
    printf("-> Le plus fort remporte toutes les cartes.\n");
    printf("La partie continue jusqu'a ce qu'un joueur n'ait plus de cartes.\n");

}
void jouer()
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char buffer[64];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", t);

    //récupère la date et l'heure pour enregistrer la partie dans un fichier de scores
    printf("\n--- Lancement d'une partie ---\n");
        //creation du main:
    Carte* hand = creer_main();
    hand = melange_fisher_yates(hand); //melanger les cartes

    File player1, player2;
    init_file(&player1);
    init_file(&player2);
    // initialise deux files (player1, player2) oour représenter les mains des joueurs
    // distribution en 2 queues:
    distribuer(hand, &player1, &player2);
    int tour = 1;
    while (!file_vide(&player1) && !file_vide(&player2) && tour<=20) //boucle de jeu: tant que les deux joueurs ont des cartes et que le nombre de tours<20
    {
        tour = jouer_manche(&player1, &player2, tour); // jouer une manche
        printf("\n");
        printf("Appuyez sur Entree pour continuer! \n"); // attend que l'utilisateur appuie sur entrée pour continuer
        printf("\n");
        getchar();
    }
    //determiner le gagnant (utiliser sprintf si on veux préparer une chaine avant de l'afficher ou l'ecrire°
    char resultat[50];
    if (file_vide(&player1) || (taille_file(&player1) < taille_file(&player2)))
        sprintf(resultat, "Joueur 2 gagne !");
    else if (file_vide(&player2)  || (taille_file(&player1) > taille_file(&player2)))
        sprintf(resultat, "Joueur 1 gagne !");
    else
        sprintf(resultat, "Partie arretee apres 20 tours.");
    // affiche un tableau recapitulatif contenant le nombre de tours, la date de la partie, les cartes collectés
    printf("\n=== FIN DE PARTIE ===\n");
    if (file_vide(&player1) || (taille_file(&player1) < taille_file(&player2)))
        printf(">>> Joueur 2 gagne la partie !\n");
    else if (file_vide(&player2)  || (taille_file(&player1) > taille_file(&player2)))
        printf(">>> Joueur 1 gagne la partie !\n");
    printf("Recapitulatif :\n");
    printf("Tours joues : %d\n", tour-1);
    printf("Score final -> J1: %d cartes | J2: %d cartes\n", taille_file(&player1), taille_file(&player2));



    printf("\n>>> %s\n", resultat);
    FILE *f = fopen("scores.txt", "a");
    if (f != NULL)
    {
        fprintf(f, "Partie terminee : %s\n", resultat);
        fprintf(f, "Tours joues : %d\n", tour-1);
        fprintf(f, "Score final -> J1: %d cartes | J2: %d cartes\n\n", taille_file(&player1), taille_file(&player2));
        fprintf(f, "Date et heure   : %s\n", buffer);
        fclose(f);
    }
    // Libération mémoire
    free_file(&player1);
    free_file(&player2);
}
void afficher_scores()
{
    // Ouvre le fichier scores.txt en lecture.
    //Si le fichier n’existe pas, affiche un message.
    //Sinon, lit et affiche chaque ligne (historique des parties).
    //Ferme le fichier.

    FILE *f = fopen("scores.txt", "r"); //lecture de fichier texte
    if (f== NULL)
    {
        printf("\nAucun score enregistre pour l'instant. \n"); //rien a afficher
        return ;
    }
    printf("\n--- HISTORIQUE DES SCORES ---\n"); //ceci est l'enregistrement
    char ligne[256];
    while (fgets (ligne, sizeof(ligne),f))
    {
        printf("%s", ligne);
    }
    fclose(f);
}
void resoudre_bataille(File *p1, File *p2, Pile *bataille) {
    // Chaque joueur pose une carte cachée et une carte visible
    Carte *cache1 = defiler(p1);
    Carte *cache2 = defiler(p2);
    Carte *visible1 = defiler(p1);
    Carte *visible2 = defiler(p2);

    // Empiler les cartes cachées et visibles
    if (cache1) empiler(bataille, cache1);
    if (cache2) empiler(bataille, cache2);
    if (visible1) empiler(bataille, visible1);
    if (visible2) empiler(bataille, visible2);

    // Vérifier si un joueur n'a pas assez de cartes
    if (!visible1) {
        vider_dans_file(bataille, p2);
        printf(">>> Joueur 2 remporte la bataille (faute de cartes)\n");
        return;
    }
    if (!visible2) {
        vider_dans_file(bataille, p1);
        printf(">>> Joueur 1 remporte la bataille (faute de cartes)\n");
        return;
    }
    printf("\n");
    // Affichage des cartes visibles
    printf("\033[1;34mJoueur 1 joue : [%d de %s]\033[0m\n", visible1->valeur, visible1->couleur); // bleu
    printf("\033[1;32mJoueur 2 joue : [%d de %s]\033[0m\n", visible2->valeur, visible2->couleur); // vert

    // Comparaison
    if (visible1->valeur > visible2->valeur)
    {
        int nbCartes = taille_pile(bataille);
        vider_dans_file(bataille, p1);
        printf("\033[1;34m>>> Joueur 1 remporte la bataille (+%d cartes)\033[0m\n", nbCartes);
    } else if (visible2->valeur > visible1->valeur)
    {
        int nbCartes = taille_pile(bataille);
        vider_dans_file(bataille, p2);
        printf("\033[1;32m>>> Joueur 2 remporte la bataille (+%d cartes)\033[0m\n", nbCartes);
    } else
    {
        // Égalité encore -> récursion
        printf(">>> Nouvelle bataille !\n");
        resoudre_bataille(p1, p2, bataille);
    }
}
int jouer_manche(File *p1, File* p2, int tour)
{
    printf("\033[1;33m--- MANCHE #%d ---\033[0m\n", tour);   // manche en jaune
    Carte *c1 = defiler(p1);
    Carte *c2 = defiler(p2);
    // retirer une carte de chaque joueur
    if (c1 == NULL || c2 == NULL)
        return tour; //fin de partie

    printf("\033[1;34mJoueur 1 joue : [%d de %s]\033[0m\n", c1->valeur, c1->couleur); // bleu
    printf("\033[1;32mJoueur 2 joue : [%d de %s]\033[0m\n", c2->valeur, c2->couleur); // vert

    if (c1->valeur > c2->valeur)
    {
        enfiler(p1, c1);
        enfiler(p1, c2);
        printf("\033[1;34m>>> Joueur 1 remporte la manche ! ( + 2 cartes) <<<\033[0m \n ");
    } //si J1 gagne, ses cartes sont ajoutées à sa file
    else if (c1->valeur < c2->valeur)
    {
        enfiler(p2, c1);
        enfiler(p2, c2);
        printf("\033[1;32m>>> Joueur 2 remporte la manche ! ( + 2 cartes) <<< \033[0m\n ");
    }
    //si J2 gagne, ses cartes sont ajoutées à sa file
    else
        //en cas d'égalité, déclencher une bataille-->
    {
    printf("\033[1;31m>>> BATAILLE ! Cartes cachees posees ... \033[0m\n"); // rouge
    getchar();
    printf("\n");
    Pile bataille;
    init_pile(&bataille);

    // Empiler les cartes initiales
    empiler(&bataille, c1);
    empiler(&bataille, c2);

    // Résoudre la bataille récursivement
    resoudre_bataille(p1, p2, &bataille);
    }

    // Score après la manche
    printf("\n");
    printf("\033[1;36m Score -> J1: %d cartes | J2: %d cartes\033[0m\n" , taille_file(p1), taille_file(p2));
    return tour+1;
}

void distribuer(Carte* hand, File* p1, File *p2)
// distribuer les cartes du paquet initial(hand) alternativement entre les deux jouers
{
    int compt =0 ;
    while(hand !=NULL)
    {
        Carte *next = hand->next;
        if (compt % 2 ==0) // utiliser un compteur 'compt' pour alterner: pair -> J1/ impair -> J2
            enfiler (p1,hand);
        else
            enfiler (p2,hand);
        hand = next;
        compt++;
    }
}
