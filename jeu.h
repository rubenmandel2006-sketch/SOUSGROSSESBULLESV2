#ifndef JEU_H
#define JEU_H

#include "entites.h"

/* La boucle d'une partie : renvoie le score final */
int jouer_partie(char* pseudo, int niveau_depart);

/* La boucle d'un niveau classique : 1 = gagne, 0 = perdu, -1 = echap */
int jouer_niveau(char* pseudo, int niveau, int* score);

/* La boucle du niveau du Boss */
int jouer_boss(char* pseudo, int* score);

/* Pour faire bouger les bulles */
void bouger_bulles(Bulle* b);

/* Pour faire bouger les tirs */
void bouger_tirs(Projectile* t);

/* Pour faire bouger les particules */
void bouger_particules(Particule* p);

/* Pour faire bouger les popups */
void bouger_popups(PopupScore* p);

/* Pour gerer les collisions tirs / bulles avec score */
void gerer_collisions(Projectile* t, Bulle* b, Particule* part,
                      PopupScore* pop, int* score, int* combo, int* tick_combo);

/* Pour mettre les bulles au depart */
void init_bulles_niveau(Bulle* b, int niveau);

/* Compte les bulles encore actives */
int compter_bulles(Bulle* b);

/* Pour bouger le boss */
void bouger_boss(Boss* b, Bulle* bulles);

#endif
