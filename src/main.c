#include "jeu.h"

int main()
{
     Jeu jeu;
     
     initJeu(&jeu);
     
     lireNomsJoueurs(&jeu);
     
     addAnimal(&jeu.podium_rouge, "LION");
     addAnimal(&jeu.podium_rouge, "OURS");
     addAnimal(&jeu.podium_bleu, "ELEPHANT");
     
     
     while (nbCartes(&jeu.pioche) > 0 && nbCartes(&jeu.defausse) < MAX_CARTES)
     {
          lancerPartie(&jeu);
          afficherResultatPartie(&jeu.tab_joueurs);
     }
     
     return 0;
}
