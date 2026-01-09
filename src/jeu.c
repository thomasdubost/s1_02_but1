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

int jouerTour(Jeu *jeu)
{
     char current_command_line[MAX_COMMAND];

     Carte carte_piocher = tirerCarte(&jeu->pioche);

     afficherOrdresDisponibles(&jeu->ordres);
     printf("\n");
     afficherPodiums(&jeu->podium_rouge, &jeu->podium_bleu, &carte_piocher.rouge, &carte_piocher.bleu);
     printf("\n");

     // Lit une seule commande pour ce tour
     while (fgets(current_command_line, MAX_COMMAND, stdin) != NULL)
     {
           // Ignore empty lines
           if (strlen(current_command_line) <= 1)
           {
                continue;
           }

           int tour_valide = handleMove(current_command_line, &jeu->tab_joueurs, &jeu->podium_rouge, &jeu->podium_bleu, jeu->current_id, &jeu->ordres);
           if (tour_valide)
           {
                // Vérifie si la séquence correspond à la carte
                if (comparePodiums(&jeu->podium_bleu, &carte_piocher.bleu) == 1 && comparePodiums(&jeu->podium_rouge, &carte_piocher.rouge) == 1)
                {
                     // Met à jour le score du joueur actuel
                     Joueur *current_joueur = dynamicArrayGet(jeu->tab_joueurs.joueurs, jeu->current_id - 1);
                     current_joueur->score++;
                     printf("Tour réussi pour %s!\n", current_joueur->nom);
                     addCarte(&jeu->defausse, carte_piocher);
                     return 1; // Tour réussi
                }
                else
                {
                     Joueur *current_joueur = dynamicArrayGet(jeu->tab_joueurs.joueurs, jeu->current_id - 1);
                     printf("La sequence ne conduit pas à la situation attendue -- %s ne peut plus jouer durant ce tour\n", current_joueur->nom);
                     addCarte(&jeu->defausse, carte_piocher);
                     return 1; // Tour échoué mais passe au joueur suivant
                }
           }
           else
           {
                // Tour invalide, le même joueur doit rejouer
                printf("Tour invalide. %s doit rejouer.\n", getJoueur(&jeu->tab_joueurs, jeu->current_id - 1).nom);
                return 0; // Échec, même joueur rejoue
           }
     }
     
     return 0; // En cas d'erreur de lecture
}

void verifieSiLeTourEstValide(Carte *carte, Podium *podium_rouge, Podium *podium_bleu, Joueur *joueur)
{
     if(comparePodiums(podium_bleu, &carte->bleu) == 1 && comparePodiums(podium_rouge, &carte->rouge) == 1)
     {
          ++joueur->score;   
     }
     printf("La sequence ne conduit pas à la situation attendue -- %s ne peut plus jouer durant ce tour", joueur->nom);
}