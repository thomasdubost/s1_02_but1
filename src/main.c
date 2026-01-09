#include "jeu.h"

int main()
{
     Jeu jeu;
     
     initJeu(&jeu);
     
     lireNomsJouweurs(&jeu);
     
     addAnimal(&jeu.podium_rouge, "LION");
     addAnimal(&jeu.podium_bleu, "ELEPHANT");
     addAnimal(&jeu.podium_rouge, "OURS");
     
     // Boucle de jeu principale : continue tant qu'il y a des cartes
     while (nbCartes(&jeu.pioche) > 0 && nbCartes(&jeu.defausse) < MAX_CARTES)
     {
          // Chaque tour de jeu = une carte piochée
          if (jouerTour(&jeu))
          {
               // Tour réussi, passe au joueur suivant
               jeu.current_id = (jeu.current_id % nbJoueurs(&jeu.tab_joueurs)) + 1;
          }
          else
          {
               // Tour échoué, même joueur rejoue (current_id ne change pas)
          }
     }
     
     afficherResultatPartie(&jeu.tab_joueurs);
     return 0;
}
