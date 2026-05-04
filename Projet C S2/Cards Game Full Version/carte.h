#ifndef CARTE_H_INCLUDED
#define CARTE_H_INCLUDED
// declaration de la structure carte
typedef struct carte
{
    int valeur;        // 2 à 14 (As = 14)
    char couleur[10];  // Coeur, Carreau, Trèfle, Pique
    struct carte *next; // pointeur qui se pointe vers la carte suivante
} Carte;
// les fonctions qui concernent les cartes
Carte* creation_carte(int x, char suit[]); // fonction qui sert à creer les cartes pour chaque joueur
void afficher_main(Carte* tete); //afficher la main du joueur



#endif // CARTE_H_INCLUDED
