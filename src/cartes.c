#include "cartes.h"
#include "dynamic_array.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ANIMAUX 10
#define MAX_LINE 256

void swapAnimals(Animal **array, int i, int j)
{
     Animal *temp = array[i];
     array[i] = array[j];
     array[j] = temp;
}

void createCarteFromSplit(Animal **animals, int n, int split, Cartes *cartes)
{
     Carte carte;
     initPodium(&carte.rouge);
     initPodium(&carte.bleu);
     
     for (int i = 0; i < n; i++)
     {
          if (i < split)
          {
               addAnimal(&carte.rouge, *animals[i]);
          }
          else
          {
               addAnimal(&carte.bleu, *animals[i]);
          }
     }
     
     addCarte(cartes, carte);
}

void heapPermute(Animal **animals, int n, int size, Cartes *cartes)
{
     if (size == 1)
     {
          for (int split = 0; split <= n; split++)
          {
               createCarteFromSplit(animals, n, split, cartes);
          }
          return;
     }
     
     for (int i = 0; i < size; i++)
     {
          heapPermute(animals, n, size - 1, cartes);
          
          if (size % 2 == 1)
          {
               swapAnimals(animals, 0, size - 1);
          }
          else
          {
               swapAnimals(animals, i, size - 1);
          }
     }
}

void initPioche(Cartes *cartes)
{
     cartes->cartes = dynamicArrayCreate(sizeof(Carte), MAX_CARTES);
     remplirPioche(cartes);
}

void remplirPioche(Cartes *cartes)
{
     FILE *file = fopen("crazy.cfg", "r");
     if (file == NULL)
     {
          return;
     }
     
     char line[MAX_LINE];
     if (fgets(line, MAX_LINE, file) == NULL)
     {
          fclose(file);
          return;
     }
     
     int n = 0;
     Animal animaux[MAX_ANIMAUX];
     char *token = strtok(line, " \n");
     
     while (token != NULL && n < MAX_ANIMAUX)
     {
          strncpy(animaux[n], token, MAX_ANIMAL_NAME - 1);
          animaux[n][MAX_ANIMAL_NAME - 1] = '\0';
          n++;
          token = strtok(NULL, " \n");
     }
     
     fclose(file);
     
     if (n == 0)
     {
          return;
     }
     
     Animal *animaux_pointeurs[MAX_ANIMAUX];
     for (int i = 0; i < n; i++)
     {
          animaux_pointeurs[i] = &animaux[i];
     }
     
     heapPermute(animaux_pointeurs, n, n, cartes);
}

void initDefausse(Cartes *cartes)
{
     cartes->cartes = dynamicArrayCreate(sizeof(Carte), MAX_CARTES);
}

void addCarte(Cartes *cartes, Carte carte)
{
     dynamicArrayAdd(cartes->cartes, &carte);
}

Carte getCarte(Cartes *cartes, int index)
{
     Carte *carte_ptr = dynamicArrayGet(cartes->cartes, index);
     if (carte_ptr == NULL)
     {
          Carte empty = {0};
          return empty;
     }
     return *carte_ptr;
}

int nbCartes(Cartes *cartes)
{
     return dynamicArraySize(cartes->cartes);
}

void melangerCartes(Cartes *cartes)
{
     int n = nbCartes(cartes);
     if (n <= 1) return;
     
     srand(time(NULL));
     
     for (int i = n - 1; i > 0; i--)
     {
          int j = rand() % (i + 1);
          
          Carte *carte_i = dynamicArrayGet(cartes->cartes, i);
          Carte *carte_j = dynamicArrayGet(cartes->cartes, j);
          
          Carte temp = *carte_i;
          *carte_i = *carte_j;
          *carte_j = temp;
     }
}

Carte tirerCarte(Cartes *cartes)
{
     if (nbCartes(cartes) == 0)
     {
          Carte empty = {0};
          return empty;
     }
     
     Carte derniere_carte = getCarte(cartes, nbCartes(cartes) - 1);
     dynamicArrayRemoveLast(cartes->cartes);
     return derniere_carte;
}