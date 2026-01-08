#pragma once
#define MAX_COMMAND 256
#define FIRST_CARD 0
#define PREMIER_JOUEUR 1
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

void verifieSiLeTourEstValide(Carte *carte, Podium *podium_rouge, Podium *podium_bleu, Joueur *joueur);
