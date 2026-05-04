// carte.c
#include "carte.h"
#include <stdio.h>
#include <stdlib.h>

#include <string.h> // nécessaire pour strcpy

Carte* creation_carte(int x, char suit[]) // x pour la valeur numerique de la carte, suit[] chaine représentant la couleur
{
    Carte *nouveau = malloc(sizeof(Carte));// alloue dynamiquement de la mémoire pour une structure Carte
    if (nouveau != NULL) // verifie que l'allocation a réussi
    {
        nouveau->valeur = x; // stocker la valeur numerique de la carte dans le champ (valeur)
        strcpy(nouveau->couleur, suit); // copie directe de la chaîne suit dans le champ couleur de la carte
        nouveau->next = NULL; // Initialise le pointeur vers la carte suivante à null (la carte est seule pour l’instant).
    }
    return nouveau; // retourner l'adresse de la nouvelle carte
}
