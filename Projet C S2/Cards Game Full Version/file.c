#include <stdlib.h>
#include "file.h"

void init_file(File* f)
{
    f->debut=NULL;
    f->fin=NULL;
}
// initialise une file vide: les pointeurs debut et fin sont mis à NULL
void enfiler(File* f, Carte* c)
{
    c->next=NULL;              // La carte ajoutée n’a pas de suivant
    if (f->fin)                // Si la file n’est pas vide
        f->fin->next=c;        // L’ancienne fin pointe vers la nouvelle carte
    else
        f->debut=c;            // Sinon, la carte devient aussi le début
    f->fin=c;                  // Dans tous les cas, la nouvelle carte est la fin
}


Carte* defiler(File* f)
{
    if (!f->debut)             // Si la file est vide
        return NULL;           // Rien à retirer
    Carte* c=f->debut;         // Sauvegarde la première carte
    f->debut=f->debut->next;   // Avance le début vers la carte suivante
    if (!f->debut)             // Si la file est maintenant vide
        f->fin=NULL;           // Met fin à NULL aussi
    return c;                  // Retourne la carte retirée (à traiter/libérer ailleurs (free_file))
}

int taille_file(File* f) // parcourir la file depuis le debut, compter et retourner le nombre de cartes
{
    int c=0;
    Carte* tmp=f->debut;
    while(tmp)
    {
        c++;
        tmp=tmp->next;
    }
    return c;
}

int file_vide(File* f) // verifie si la file est vide ( 1 si vrai, 0 si faux)
{
    return (f->debut==NULL);
}

void free_file(File* f)
{
    Carte* tmp;
    while(f->debut) // Tant qu’il reste des cartes
    {
        tmp=f->debut;          // Sauvegarde la carte courante
        f->debut=f->debut->next; // Avance au suivant
        free(tmp);             // Libère la mémoire de la carte
    }
    f->fin=NULL;               // Met fin à NULL (file vide)
}
