#include "jeu.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void initJeu(Jeu *jeu)
{
     jeu->current_id = 0;
     initPodium(&jeu->podium_rouge);
     initPodium(&jeu->podium_bleu);
     initPioche(&jeu->pioche);
     initDefausse(&jeu->defausse);
     init_joueurs(&jeu->tab_joueurs);
     initOrdres(&jeu->ordres);
}

int isNomValide(char *nom)
{
     if (strlen(nom) != 2)
     {
          return 0;
     }
     if (!isupper(nom[0]) || !isupper(nom[1]))
     {
          return 0;
     }
     return 1;
}

void lireNomsJoueurs(Jeu *jeu)
{
     char ligne[MAX_COMMAND];
     if (fgets(ligne, MAX_COMMAND, stdin) == NULL)
     {
          return;
     }
     
     char *token = strtok(ligne, " \n");
     while (token != NULL)
     {
          if (isNomValide(token))
          {
               add_joueur(&jeu->tab_joueurs, token);
          }
          else
          {
               printf("Nom invalide. Le nom doit faire 2 lettres majuscules.\n");
          }
          token = strtok(NULL, " \n");
     }
     jeu->current_id = 1;
}

void lancerPartie(Jeu *jeu)
{
     char current_command_line[MAX_COMMAND];
     afficherOrdresDisponibles(&jeu->ordres);

     while (fgets(current_command_line, MAX_COMMAND, stdin) != NULL)
     {
          int tour_valide = handleMove(current_command_line, &jeu->tab_joueurs, &jeu->podium_rouge, &jeu->podium_bleu, jeu->current_id, &jeu->ordres);
          if (tour_valide)
          {
               jeu->current_id = (jeu->current_id + 1) % nbJoueurs(&jeu->tab_joueurs);
          }
     }
}
