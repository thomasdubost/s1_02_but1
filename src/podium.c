#include <stdlib.h>
#include <string.h>
#include "podium.h"
#include "dynamic_array.h"
#define MAX_TMP 10

void initPodium(Podium *podium)
{
     podium->animals = dynamicArrayCreate(sizeof(Animal), 3);
}

void addAnimal(Podium *podium, char *animal)
{
     Animal new_animal;
     strncpy(new_animal, animal, MAX_ANIMAL_NAME - 1);
     new_animal[MAX_ANIMAL_NAME - 1] = '\0';
     dynamicArrayAdd(podium->animals, new_animal);
}

char *getFirstAnimal(Podium *podium)
{
     Animal *animal_ptr = dynamicArrayGet(podium->animals, dynamicArraySize(podium->animals) - 1);
     if (animal_ptr == NULL)
     {
          static char empty[] = "";
          return empty;
     }
     return *animal_ptr;
}

char *getLastAnimal(Podium *podium)
{
     Animal *animal_ptr = dynamicArrayGet(podium->animals, 0);
     if (animal_ptr == NULL)
     {
          static char empty[] = "";
          return empty;
     }
     return *animal_ptr;
}

void moveAnimal(Podium *src, Podium *dest)
{
     char *animal = getFirstAnimal(src);
     addAnimal(dest, animal);
     dynamicArrayRemoveLast(src->animals);
}

void swapAnimal(Podium *podium1, Podium *podium2)
{
     // Récupère les animaux du haut de pile (derniers éléments)
     char *animal1 = getFirstAnimal(podium1);
     char *animal2 = getFirstAnimal(podium2);
     
     Animal tmp1, tmp2;
     strncpy(tmp1, animal1, MAX_ANIMAL_NAME - 1);
     strncpy(tmp2, animal2, MAX_ANIMAL_NAME - 1);
     tmp1[MAX_ANIMAL_NAME - 1] = '\0';
     tmp2[MAX_ANIMAL_NAME - 1] = '\0';
     
     // Supprime les animaux du haut de pile
     dynamicArrayRemoveLast(podium1->animals);
     dynamicArrayRemoveLast(podium2->animals);
     
     // Ajoute les animaux échangés en haut de pile
     dynamicArrayAdd(podium2->animals, tmp1);
     dynamicArrayAdd(podium1->animals, tmp2);
}

void topAnimal(Podium *podium)
{
     Animal *first = dynamicArrayGet(podium->animals, dynamicArraySize(podium->animals) - 1);
     Animal *last = dynamicArrayGet(podium->animals, 0);
     if (first != NULL && last != NULL)
     {
          Animal tmp;
          strncpy(tmp, *first, MAX_ANIMAL_NAME - 1);
          tmp[MAX_ANIMAL_NAME - 1] = '\0';
          strncpy(*first, *last, MAX_ANIMAL_NAME - 1);
          (*first)[MAX_ANIMAL_NAME - 1] = '\0';
          strncpy(*last, tmp, MAX_ANIMAL_NAME - 1);
          (*last)[MAX_ANIMAL_NAME - 1] = '\0';
     }
}

int comparePodiums(Podium *podium_actuel, Podium *podium_carte)
{
    if (dynamicArraySize(podium_actuel->animals) != dynamicArraySize(podium_carte->animals))
    {
        return 0;
    }
    // Compare du haut vers le bas (ordre logique des piles)
    int size = dynamicArraySize(podium_actuel->animals);
    for (int i = 0; i < size; i++)
    {
         // Index depuis le haut (dernier élément) vers le bas (premier élément)
         int index_actuel = size - 1 - i;
         int index_carte = size - 1 - i;
         
         Animal *animal_du_podium_actuel = (Animal *)dynamicArrayGet(podium_actuel->animals, index_actuel);
         Animal *animal_du_podium_carte = (Animal *)dynamicArrayGet(podium_carte->animals, index_carte);
        if (strcmp(*animal_du_podium_actuel, *animal_du_podium_carte) != 0)
        {
            return 0;
        }
    }
    return 1;
}

void afficherPodium(Podium *podium)
{
     int nb_animaux = dynamicArraySize(podium->animals);
     if (nb_animaux == 0)
     {
          printf("----\n");
          return;
     }
     
     for (int i = 0; i < nb_animaux; i++)
     {
          Animal *animal = dynamicArrayGet(podium->animals, i);
          if (animal != NULL)
          {
               printf("%s\n", *animal);
          }
     }
}
