#pragma once
#define MAX_CARTES 24
#include "podium.h"
#include "dynamic_array.h"
typedef struct
{
     Podium rouge;
     Podium bleu;
} Carte;

typedef struct
{
     DynamicArray *cartes;
}Cartes;

void initPioche(Cartes *cartes);

void remplirPioche(Cartes *cartes);

void initDefausse(Cartes *cartes);

void addCarte(Cartes *cartes, Carte carte);

Carte getCarte(Cartes *cartes, int index);

int nbCartes(Cartes *cartes);

void melangerCartes(Cartes *cartes);

Carte tirerCarte(Cartes *cartes);

