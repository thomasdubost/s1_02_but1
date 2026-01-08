#pragma once
#include "joueur.h"
#include "podium.h"
#include "ordres.h"
enum
{
     FIRST_LETTER,
     SECOND_LETTER,
     END_OF_LINE
};

char *parseCommand(char *command_line);

int assertItsYourTurn(Joueurs *joueurs, const char *joueur, int current_id);

void executeOrdre(Podium *podium_rouge, Podium *podium_bleu, char *ordre);

void afficherPodiums(Podium *saved_podium_rouge, Podium *saved_podium_bleu, Podium *podium_rouge, Podium *podium_bleu);

int handleMove(char *command_line, Joueurs *joueurs, Podium *podium_rouge, Podium *podium_bleu, int current_id, Ordres *ordres);



void afficherResultatPartie(Joueurs *joueurs);

