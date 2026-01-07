#pragma once
#define MAX_COMMAND 256
#include "podium.h"
#include "cartes.h"
#include "joueur.h"
#include "partie.h"
#include "ordres.h"

typedef struct
{
     Podium podium_rouge;
     Podium podium_bleu;
     Cartes pioche;
     Cartes defausse;
     Joueurs tab_joueurs;
     Ordres ordres;
     int current_id;
} Jeu;

void initJeu(Jeu *jeu);

void lireNomsJoueurs(Jeu *jeu);

void lancerPartie(Jeu *jeu);
