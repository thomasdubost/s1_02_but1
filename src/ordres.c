#include "ordres.h"
#include <stdio.h>
#include <string.h>
#include "podium.h"

void initOrdres(Ordres *ordres)
{
     FILE *file = fopen("crazy.cfg", "r");
     if (file == NULL)
     {
          ordres->nb_ordres = 0;
          return;
     }
     
     char line[MAX_ANIMAL_NAME * MAX_ORDRES];
     
     fgets(line, sizeof(line), file);
     fgets(line, sizeof(line), file);
     
     fclose(file);
     
     ordres->nb_ordres = 0;
     char *token = strtok(line, " \n");
     
     while (token != NULL && ordres->nb_ordres < MAX_ORDRES)
     {
          strncpy(ordres->ordres[ordres->nb_ordres], token, MAX_NOM_ORDRE - 1);
          ordres->ordres[ordres->nb_ordres][MAX_NOM_ORDRE - 1] = '\0';
          ordres->nb_ordres++;
          token = strtok(NULL, " \n");
     }
}

int isOrdreAutorise(Ordres *ordres, char *ordre)
{
     for (int i = 0; i < ordres->nb_ordres; i++)
     {
          if (strcmp(ordres->ordres[i], ordre) == 0)
          {
               return 1;
          }
     }
     return 0;
}

void afficherOrdresDisponibles(Ordres *ordres)
{
     for (int i = 0; i < ordres->nb_ordres; i++)
     {
          if (strcmp(ordres->ordres[i], "KI") == 0)
          {
               printf("KI (B -> R)");
          }
          else if (strcmp(ordres->ordres[i], "LO") == 0)
          {
               printf("LO (B <- R)");
          }
          else if (strcmp(ordres->ordres[i], "SO") == 0)
          {
               printf("SO (B <-> R)");
          }
          else if (strcmp(ordres->ordres[i], "NI") == 0)
          {
               printf("NI (B ^)");
          }
          else if (strcmp(ordres->ordres[i], "MA") == 0)
          {
               printf("MA (R ^)");
          }
          
          if (i < ordres->nb_ordres - 1)
          {
               printf(" | ");
          }
     }
     printf("\n");
}
