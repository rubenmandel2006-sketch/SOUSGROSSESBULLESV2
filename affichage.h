#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "entites.h"

/* le tick global pour les animations */
extern int g_tick;

/* le shake (secousse de l'ecran) */
extern int g_shake;

/* On declenche un shake */
void declencher_shake(int force);

/* Affichages individuels */
void afficher_fond(int niveau, Etoile* etoiles);
void afficher_joueur(Joueur* j);
void afficher_bulles(Bulle* b);
void afficher_tirs(Projectile* t);
void afficher_particules(Particule* p);
void afficher_popups(PopupScore* p);
void afficher_boss(Boss* b);

/* Le HUD stylise */
void afficher_hud(char* pseudo, int score, int temps, int niveau, int combo);
void afficher_barre_boss(Boss* b);

/* Affichage final : on copie page sur l'ecran avec shake */
void afficher_ecran(void);

/* Ecrans de fin */
void afficher_victoire(int score);
void afficher_defaite(int score);

/* Decompte 3 2 1 */
void afficher_decompte(int chiffre);

#endif
