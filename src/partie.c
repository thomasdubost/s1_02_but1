#include "partie.h"
#include "podium.h"
#include <string.h>
#include <stdio.h>
#define MAX_MOVE 3
#define PREMIERE_CASE 0
#define MAX_COMMAND 256

char *parseCommand(char *command_line)
{
     const char *separator = " ";
     char *string = strtok(command_line, separator);
     return string;
}

int assertItsYourTurn(Joueurs *joueurs, const char *joueur, int current_id)
{
     if (current_id == 0)
     {
          current_id = nbJoueurs(joueurs);
     }
     int index = current_id - 1;
     if (index < 0 || index >= nbJoueurs(joueurs))
     {
          return 0;
     }
     Joueur expected_joueur = getJoueur(joueurs, index);
     if (strcmp(joueur, expected_joueur.nom) == 0)
     {
          return 1;
     }
     return 0;
}

void executeOrdre(Podium *podium_rouge, Podium *podium_bleu, char *ordre)
{
     if (strcmp(ordre, "KI") == 0)
     {
          moveAnimal(podium_bleu, podium_rouge);
     }
     else if (strcmp(ordre, "LO") == 0)
     {
          moveAnimal(podium_rouge, podium_bleu);
     }
     else if (strcmp(ordre, "SO") == 0)
     {
          swapAnimal(podium_bleu, podium_rouge);
     }
     else if (strcmp(ordre, "NI") == 0)
     {
          topAnimal(podium_bleu);
     }
     else if (strcmp(ordre, "MA") == 0)
     {
          topAnimal(podium_rouge);
     }
}

void afficherPodiums(Podium *saved_podium_rouge, Podium *saved_podium_bleu, Podium *podium_rouge, Podium *podium_bleu)
{
     int max_animaux = dynamicArraySize(podium_bleu->animals);
     int rouge_animaux = dynamicArraySize(podium_rouge->animals);
     if (rouge_animaux > max_animaux)
     {
          max_animaux = rouge_animaux;
     }

     for (int i = 0; i < max_animaux; i++)
     {
          int saved_bleu_index = dynamicArraySize(saved_podium_bleu->animals) - 1 - i;
          int saved_rouge_index = dynamicArraySize(saved_podium_rouge->animals) - 1 - i;
          int bleu_index = dynamicArraySize(podium_bleu->animals) - 1 - i;
          int rouge_index = dynamicArraySize(podium_rouge->animals) - 1 - i;

           Animal *saved_bleu_animal = NULL;
           Animal *saved_rouge_animal = NULL;
           Animal *bleu_animal = NULL;
           Animal *rouge_animal = NULL;

           if (saved_bleu_index >= 0 && saved_bleu_index < dynamicArraySize(saved_podium_bleu->animals))
           {
                saved_bleu_animal = dynamicArrayGet(saved_podium_bleu->animals, saved_bleu_index);
           }
           if (saved_rouge_index >= 0 && saved_rouge_index < dynamicArraySize(saved_podium_rouge->animals))
           {
                saved_rouge_animal = dynamicArrayGet(saved_podium_rouge->animals, saved_rouge_index);
           }
           if (bleu_index >= 0 && bleu_index < dynamicArraySize(podium_bleu->animals))
           {
                bleu_animal = dynamicArrayGet(podium_bleu->animals, bleu_index);
           }
           if (rouge_index >= 0 && rouge_index < dynamicArraySize(podium_rouge->animals))
           {
                rouge_animal = dynamicArrayGet(podium_rouge->animals, rouge_index);
           }

          if (saved_bleu_animal != NULL)
          {
               printf("%-10s", *saved_bleu_animal);
          }
          else
          {
               printf("%-10s", "");
          }

          if (saved_rouge_animal != NULL)
          {
               printf("%-10s", *saved_rouge_animal);
          }
          else
          {
               printf("%-10s", "");
          }

          printf("     ");

          if (bleu_animal != NULL)
          {
               printf("%-10s", *bleu_animal);
          }
          else
          {
               printf("%-10s", "");
          }

          if (rouge_animal != NULL)
          {
               printf("%-10s", *rouge_animal);
          }
          else
          {
               printf("%-10s", "");
          }
          printf("\n");
     }
     printf("%-10s%-10s %s %-10s%-10s\n", "----", "----", "==>", "----", "----");
     printf("%-10s%-10s %s %-10s%-10s\n", "BLEU", "ROUGE", "   ", "BLEU", "ROUGE");
}

int handleMove(char *command_line, Joueurs *joueurs, Podium *podium_rouge, Podium *podium_bleu, int current_id, Ordres *ordres)
{
     // Fait une copie pour ne pas modifier l'original
     char cmd_copy[MAX_COMMAND];
     strncpy(cmd_copy, command_line, MAX_COMMAND - 1);
     cmd_copy[MAX_COMMAND - 1] = '\0';
     
     // Remove trailing newline
     cmd_copy[strcspn(cmd_copy, "\n")] = '\0';
     
     char *nom_joueur = strtok(cmd_copy, " ");
     if (nom_joueur == NULL || strlen(nom_joueur) == 0)
     {
          printf("Commande invalide - nom de joueur manquant\n");
          return 0;
     }
     if (!assertItsYourTurn(joueurs, nom_joueur, current_id))
     {
          printf("Ce n'est pas le tour de %s\n", nom_joueur);
          return 0;
     }
     char *command = strtok(NULL, " \n");
     if (command == NULL || strlen(command) == 0)
     {
          printf("Commande invalide - sequence d'ordres manquante\n");
          return 0;
     }

     Podium rouge_before, bleu_before;
     initPodium(&rouge_before);
     initPodium(&bleu_before);

     for (int i = 0; i < dynamicArraySize(podium_rouge->animals); i++)
     {
          Animal *animal = dynamicArrayGet(podium_rouge->animals, i);
          if (animal != NULL)
          {
               addAnimal(&rouge_before, *animal);
          }
     }
     for (int i = 0; i < dynamicArraySize(podium_bleu->animals); i++)
     {
          Animal *animal = dynamicArrayGet(podium_bleu->animals, i);
          if (animal != NULL)
          {
               addAnimal(&bleu_before, *animal);
          }
     }


      char tmp[MAX_MOVE];

      for (int i = 0; i < strlen(command); i += 2)
      {
          tmp[FIRST_LETTER] = command[i];
          tmp[SECOND_LETTER] = command[i + 1];
          tmp[END_OF_LINE] = '\0';

          if (isOrdreAutorise(ordres, tmp))
          {
               executeOrdre(podium_rouge, podium_bleu, tmp);
          }
          else
          {
               printf("L'ordre %s n'est pas autorise\n", tmp);
               return 0;
          }
}
       
       printf("\n");

       // Vérifie si le tour est valide (correspond à la carte)
       // Note: Cette fonction devrait être appelée depuis jeu.c avec la carte actuelle
       return 1;
}

void afficherResultatPartie(Joueurs *joueurs)
{
     for (int i = 0; i < nbJoueurs(joueurs); i++)
     {
          int id = 0;
          int score_premier_joueur = getJoueur(joueurs, PREMIERE_CASE).score;
          int tmp = score_premier_joueur;
          for (int j = 0; j < nbJoueurs(joueurs); j++)
          {
               if (tmp < getJoueur(joueurs, j).score)
               {
                    tmp = getJoueur(joueurs, j).score;
                    id = j;
               }
          }
           printf("%d %s", tmp, getJoueur(joueurs, id).nom);
      }
}

