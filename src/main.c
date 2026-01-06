#include "podium.h"
#include "cartes.h"
#include "partie.h"
#define MAX_COMMAND 256
int main()
{

     int current_id = 0;
     Podium podium_rouge;
     Podium podium_bleu;
     Cartes pioche;
     Cartes defausse;
     
     initPodium(&podium_rouge);
     initPodium(&podium_bleu);
     Joueurs tab_joueurs;
     init_joueurs(&tab_joueurs);

     char current_command_line[MAX_COMMAND];

     fgets(current_command_line, MAX_COMMAND, stdin);
     readNames(current_command_line, &tab_joueurs);
     current_id = 1;
     while (pioche.nb_cartes > 0)
     {
          while (fgets(current_command_line, MAX_COMMAND, stdin) != NULL)
          {
               printf("KI (B -> R) | LO (B <- R) | SO (B <-> R) | NI (B ^) | MA (R ^)");
               handleMove(current_command_line, &tab_joueurs, &podium_rouge, &podium_bleu, current_id);
               (current_id + 1) % tab_joueurs.nb_joueurs;
          }
          afficherResultatPartie(&tab_joueurs);
     }
}
