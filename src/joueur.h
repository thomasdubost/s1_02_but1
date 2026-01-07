#pragma once
#include "dynamic_array.h"
#define MAX_NOM_JOUEUR 3
typedef struct
{
     char nom[MAX_NOM_JOUEUR];
     int id;
     int score;
} Joueur;

typedef struct
{
     DynamicArray *joueurs;
} Joueurs;
void init_joueurs(Joueurs *joueurs);

void add_joueur(Joueurs *joueurs, char *nom);

void remove_joueur(Joueurs *joueurs, Joueur *joueur);

Joueur getJoueur(Joueurs *joueurs, int index);

int nbJoueurs(Joueurs *joueurs);
