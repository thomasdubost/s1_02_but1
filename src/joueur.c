#include "joueur.h"
#include "dynamic_array.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_joueurs(Joueurs *joueurs)
{
     joueurs->joueurs = dynamicArrayCreate(sizeof(Joueur), 2);
}

void add_joueur(Joueurs *joueurs, char *nom)
{
     Joueur new_joueur;
     new_joueur.id = dynamicArraySize(joueurs->joueurs) + 1;
     new_joueur.score = 0;
     strcpy(new_joueur.nom, nom);
     dynamicArrayAdd(joueurs->joueurs, &new_joueur);
}

void remove_joueur(Joueurs *joueurs, Joueur *joueur)
{
     for (int i = 0; i < dynamicArraySize(joueurs->joueurs); i++)
     {
          Joueur *current = dynamicArrayGet(joueurs->joueurs, i);
          if (current != NULL && current->id == joueur->id)
          {
               Joueur *last = dynamicArrayGet(joueurs->joueurs, dynamicArraySize(joueurs->joueurs) - 1);
               *current = *last;
               dynamicArrayRemoveLast(joueurs->joueurs);
               return;
          }
     }
}

Joueur getJoueur(Joueurs *joueurs, int index)
{
     Joueur *joueur_ptr = dynamicArrayGet(joueurs->joueurs, index);
     if (joueur_ptr == NULL)
     {
          Joueur empty = {0};
          return empty;
     }
     return *joueur_ptr;
}

int nbJoueurs(Joueurs *joueurs)
{
     return dynamicArraySize(joueurs->joueurs);
}