#ifndef PILE_H_INCLUDED
#define PILE_H_INCLUDED

#include "carte.h"
#include "file.h"

//On inclut les définitions de Carte et de File car la pile va manipuler des cartes et peut interagir avec une file
typedef struct pile // definition de la structure pile
{
    Carte* tete; //un seul pointeur tete qui représente le sommet de la pile(dernier élément ajouté)
} Pile;

//declaration des prototypes
void init_pile(Pile* p);
void empiler(Pile* p, Carte* c);
Carte* depiler(Pile* p);
int pile_vide(Pile* p);
int taille_pile(Pile* p);
void free_pile(Pile* p);
void vider_dans_file(Pile *p, File *f);

#endif // PILE_H_INCLUDED
