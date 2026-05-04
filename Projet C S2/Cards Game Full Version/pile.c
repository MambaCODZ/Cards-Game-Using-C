#include "pile.h"
#include "file.h"
#include <stdlib.h>
// Inclusion des fichiers d’en-tête pile.h et file.h pour utiliser les structures et prototypes
void init_pile(Pile *p) // initialise une pile vide: le pointeur tete est mis à null
{
    p->tete = NULL;
}
void empiler(Pile* p, Carte* c)
{
    c->next = p->tete;   // La nouvelle carte pointe vers l’ancienne tête
    p->tete = c;         // La nouvelle carte devient la tête (sommet de la pile (stack))
}

Carte* depiler(Pile* p)
{
    if (p->tete == NULL)     // Si la pile est vide
        return NULL;         // Rien à retirer
    Carte *c = p->tete;      // Sauvegarde la carte au sommet
    p->tete = p->tete->next; // Avance la tête vers l’élément suivant
    return c;                // Retourne la carte retirée
}

int pile_vide(Pile * p) // verifier si la pile est vie (1 si vrai, 0 si faux)
{
    return (p->tete == NULL);
}
int taille_pile(Pile *p) // parcourt la pile depuis la tete, compte et retourne le nombre de cartes
{
    int compt = 0;
    Carte *tmp = p->tete;
    while (tmp!=NULL)
    {
        compt ++;
        tmp = tmp->next;
    }
    return compt; //dernier compte de carte (resultat final des cartes)
}
void free_pile(Pile *p)
{
    Carte *tmp;
    while (p->tete != NULL)
    {
        tmp = p->tete;          // Sauvegarde la carte courante
        p->tete = p->tete->next; // Avance vers la suivante
        free(tmp);              // Libère la mémoire de la carte (optimale et important lors l'utilisation)
    }
}

void vider_dans_file(Pile *p, File *f)
{
    while (!pile_vide(p))       // Tant que la pile n’est pas vide
    {
        Carte *c = depiler(p);  // Retire une carte du sommet
        enfiler(f, c);          // Ajoute cette carte à la file
    }
}




