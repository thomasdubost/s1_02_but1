#pragma once
#define MAX_ORDRES 5
#define MAX_NOM_ORDRE 3
#include "dynamic_array.h"

typedef struct
{
     char ordres[MAX_ORDRES][MAX_NOM_ORDRE];
     int nb_ordres;
} Ordres;

void initOrdres(Ordres *ordres);

int isOrdreAutorise(Ordres *ordres, char *ordre);

void afficherOrdresDisponibles(Ordres *ordres);
