#ifndef INIT_H
#define INIT_H

#include <allegro.h>
#include "entites.h"

/* le double buffer */
extern BITMAP* page;

/* le decor de fond */
extern BITMAP* fond;

/* image victoire et defaite */
extern BITMAP* img_victoire;
extern BITMAP* img_defaite;

/* sprites du perso */
extern BITMAP* marche_droite[3];
extern BITMAP* marche_gauche[3];
extern BITMAP* saut_haut[3];
extern BITMAP* saut_droite[2];
extern BITMAP* saut_gauche[2];

/* sprites des bulles (3 tailles) */
extern BITMAP* bulles_img[3];

/* sprites du tir (3 frames) */
extern BITMAP* tir_img[3];

/* sprite du boss */
extern BITMAP* boss_img;

/* On lance Allegro */
void init_allegro(void);

/* On charge les images */
void charger_images(void);

/* On libere les images */
void liberer_images(void);

#endif