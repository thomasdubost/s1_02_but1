#pragma once
#define SIZE_PODIUM 3
#define MAX_ANIMAL_NAME 20
#include <stdio.h>
#include <string.h>
#include "dynamic_array.h"

typedef char Animal[MAX_ANIMAL_NAME];

typedef struct
{
     DynamicArray *animals;
} Podium;

void initPodium(Podium *podium);

void addAnimal(Podium *podium, char *animal);

char *getFirstAnimal(Podium *podium);

char *getLastAnimal(Podium *podium);

void moveAnimal(Podium *src, Podium *dest);

void swapAnimal(Podium *podium1, Podium *podium2);

void topAnimal(Podium *podium);

int comparePodiums(Podium *podium_actuel, Podium *podium_carte);

void afficherPodium(Podium *podium);
