#ifndef CLAVIER_H
#define CLAVIER_H

#include "entites.h"

/* Ca sert a bouger le perso */
void deplacer_joueur(Joueur* j);

/* Pour tirer */
void gerer_tir(Joueur* j, Projectile* tirs);

/* Pour le saut */
void gerer_saut(Joueur* j);

#endif
