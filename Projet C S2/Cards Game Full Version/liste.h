#ifndef LISTE_H_INCLUDED
#define LISTE_H_INCLUDED

#include "carte.h"
//On inclut carte.h car toutes les fonctions de liste manipulent des objets de type Carte.

//prototypes des fonctions
Carte* ajouter_carte_liste(Carte* tete, Carte* nouveau);
Carte* creer_main();
Carte* melange_fisher_yates(Carte* tete);



#endif // LISTE_H_INCLUDED
