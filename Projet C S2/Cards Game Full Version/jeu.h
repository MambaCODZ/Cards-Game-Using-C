#ifndef JEU_H_INCLUDED
#define JEU_H_INCLUDED
// géneralement la declaration des fonctions de jeu est necessaire pour qu'elle soit en marche c'est pour cela on a placé des headers dont elle fait appelle au fonctions dans le docs sources
#include "file.h"
#include "pile.h"
#include "liste.h"
// On inclut les définitions des structures et fonctions liées aux files, piles et listes.
//Le jeu utilise ces trois structures pour gérer les cartes et les joueurs.

//prototype des fonctions
void afficher_regles();
void jouer();
void afficher_scores();
int jouer_manche(File* p1, File* p2, int tour);
void resoudre_bataille(File* p1, File* p2, Pile* bataille);
void distribuer(Carte* hand, File* p1, File* p2);



#endif // JEU_H_INCLUDED
