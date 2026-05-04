#include "liste.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


Carte* ajouter_carte_liste(Carte* tete, Carte* nouveau)
{
    if (!tete)
        return nouveau;              // Si la liste est vide, la nouvelle carte devient la tête
    Carte* tmp = tete;
    while (tmp->next)                // Parcourt la liste jusqu’à la dernière carte
        tmp = tmp->next;
    tmp->next = nouveau;             // Ajoute la nouvelle carte à la fin
    return tete;                     // Retourne la tête (inchangée)
}


Carte* creer_main()
//créer un paquet de 52 cartes, 26 pour chaque joueur
{
    Carte* main = NULL;
    for (int i=2; i<=14; i++)
    {
        //géneralement, c'est la création,l'ajout,le placement a la fin de la liste
        main = ajouter_carte_liste(main, creation_carte(i,"Coeur"));
        main = ajouter_carte_liste(main, creation_carte(i,"Trefle"));
        main = ajouter_carte_liste(main, creation_carte(i,"Carreau"));
        main = ajouter_carte_liste(main, creation_carte(i,"Pique"));
        //printf("%s",main); a éte utilisé afin de tester le démarche et mieux debugger
    }
    return main; // retourner la tete de la liste représentant le paquet
}

Carte* melange_fisher_yates(Carte* tete)
{
    Carte* tmp = tete;
    Carte* cartes[52];               // Tableau temporaire pour stocker les pointeurs
    int n=0;
    while (tmp && n<52)
    {            // Remplit le tableau avec les cartes de la liste
        cartes[n++] = tmp;
        tmp=tmp->next;
    }
    srand(time(NULL));               // Initialise le générateur aléatoire
    for (int i=n-1; i>0; i--)
    {      // Algorithme Fisher–Yates
        int j = rand()%(i+1);        // Choisit un indice aléatoire
        Carte* aux = cartes[i];      // Échange cartes[i] et cartes[j]
        cartes[i]=cartes[j];
        cartes[j]=aux;
    }
    for (int i=0; i<n-1; i++)        // Reconstruit la liste chaînée
        cartes[i]->next=cartes[i+1];
    cartes[n-1]->next=NULL;          // Dernière carte pointe vers NULL
    return cartes[0];                // Retourne la nouvelle tête
}
