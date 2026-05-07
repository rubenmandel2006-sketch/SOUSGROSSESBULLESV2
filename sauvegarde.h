#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#define MAX_SCORES 5

/* Pour stocker un score */
typedef struct {
    char pseudo[50];
    int score;
} Score;

/* Pour sauvegarder une partie en cours */
void sauvegarder(char* pseudo, int niveau);

/* Pour charger une partie */
int charger(char* pseudo);

/* Pour ajouter un score dans le top */
void ajouter_score(char* pseudo, int score);

/* Pour lire le top des scores */
int lire_top_scores(Score* tab);

#endif
