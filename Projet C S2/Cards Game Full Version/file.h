#ifndef FILE_H_INCLUDED
#define FILE_H_INCLUDED

#include "carte.h"

// On inclut le fichier carte.h car la file manipule des objets de type Carte.
//Cela permet d’utiliser la structure Carte dans ce fichier
//initialisation de la file
typedef struct file
{
    Carte* debut;   // pointeur vers la première carte de la file
    Carte* fin;     // pointeur vers la dernière carte de la file
} File;

//declaration des prototypes
void init_file(File* f);
void enfiler(File* f, Carte* c);
Carte* defiler(File* f);
int taille_file(File* f);
int file_vide(File* f);
void free_file(File* f);




#endif // FILE_H_INCLUDED
