#include "entites.h"
#include <stdlib.h>
#include <math.h>

/* Init du joueur au debut du niveau */
void init_joueur(Joueur* j)
{
    j->x = LARGEUR / 2;
    j->y = SOL - 140;
    j->tx = 100;
    j->ty = 140;
    j->vie = 1;
    j->direction = 0;
    j->saut = 0;
    j->vy = 0;
    j->frame = 0;
    j->compteur = 0;
}

/* Creer le tableau des bulles avec malloc */
Bulle* creer_bulles(void)
{
    Bulle* tab;
    int i;
    tab = (Bulle*)malloc(sizeof(Bulle) * MAX_BULLES);
    for (i = 0; i < MAX_BULLES; i++) {
        tab[i].active = 0;
    }
    return tab;
}

/* Creer le tableau des tirs */
Projectile* creer_tirs(void)
{
    Projectile* tab;
    int i;
    tab = (Projectile*)malloc(sizeof(Projectile) * MAX_TIRS);
    for (i = 0; i < MAX_TIRS; i++) {
        tab[i].active = 0;
        tab[i].tx = 25;
        tab[i].ty = 50;
        tab[i].frame = 0;     /* init frame à 0 */
        tab[i].compteur = 0;  /* init timer à 0 */
    }
    return tab;
}

/* Creer le tableau des particules */
Particule* creer_particules(void)
{
    Particule* tab;
    int i;
    tab = (Particule*)malloc(sizeof(Particule) * MAX_PARTICULES);
    for (i = 0; i < MAX_PARTICULES; i++) {
        tab[i].active = 0;
    }
    return tab;
}

/* Creer le tableau des popups de score */
PopupScore* creer_popups(void)
{
    PopupScore* tab;
    int i;
    tab = (PopupScore*)malloc(sizeof(PopupScore) * MAX_POPUPS);
    for (i = 0; i < MAX_POPUPS; i++) {
        tab[i].active = 0;
    }
    return tab;
}

/* Creer le tableau des etoiles du fond */
Etoile* creer_etoiles(void)
{
    Etoile* tab;
    int i;
    tab = (Etoile*)malloc(sizeof(Etoile) * MAX_ETOILES);
    for (i = 0; i < MAX_ETOILES; i++) {
        tab[i].x = rand() % LARGEUR;
        tab[i].y = rand() % HAUTEUR;
        tab[i].taille = 1 + rand() % 2;
        tab[i].phase = rand() % 100;
    }
    return tab;
}

/* Creer le boss */
Boss* creer_boss(void)
{
    Boss* b;
    b = (Boss*)malloc(sizeof(Boss));
    b->active = 0;
    return b;
}

/* On libere la memoire */
void detruire_bulles(Bulle* b)       { free(b); }
void detruire_tirs(Projectile* t)    { free(t); }
void detruire_particules(Particule* p) { free(p); }
void detruire_popups(PopupScore* p)  { free(p); }
void detruire_etoiles(Etoile* e)     { free(e); }
void detruire_boss(Boss* b)          { free(b); }

/* Pour ajouter une bulle dans le tableau */
void ajouter_bulle(Bulle* tab, int x, int y, int taille, int dir, int couleur)
{
    int i;
    for (i = 0; i < MAX_BULLES; i++) {
        if (tab[i].active == 0) {
            tab[i].active = 1;
            tab[i].x = x;
            tab[i].y = y;
            tab[i].taille = taille;
            tab[i].couleur = couleur;

            /* taille du sprite selon le type */
            if (taille == 0) { tab[i].tx = 60; tab[i].ty = 60; }
            if (taille == 1) { tab[i].tx = 120; tab[i].ty = 120; }
            if (taille == 2) { tab[i].tx = 180; tab[i].ty = 180; }

            /* vitesse selon la direction */
            if (dir == 0) {
                tab[i].vx = 2.5;
            } else {
                tab[i].vx = -2.5;
            }
            tab[i].vy = -3.5;
            return;
        }
    }
}

/* Pour ajouter un tir dans le tableau */
void ajouter_tir(Projectile* tab, int x, int y)
{
    int i;
    for (i = 0; i < MAX_TIRS; i++) {
        if (tab[i].active == 0) {
            tab[i].active = 1;
            tab[i].x = x;
            tab[i].y = y;
            tab[i].frame = 0;      /* On commence à la première image */
            tab[i].compteur = 0;   /* On remet le timer à zéro */
            return;
        }
    }
}

/* Pour faire une explosion de particules */
void exploser_particules(Particule* tab, int x, int y, int r, int g, int b)
{
    int i, n;
    float angle, vitesse;

    n = 0;
    for (i = 0; i < MAX_PARTICULES && n < 18; i++) {
        if (tab[i].active == 0) {
            tab[i].active = 1;
            tab[i].x = x;
            tab[i].y = y;

            angle = (rand() % 360) * 3.14159 / 180.0;
            vitesse = 2.0 + (rand() % 50) / 10.0;

            tab[i].vx = cos(angle) * vitesse;
            tab[i].vy = sin(angle) * vitesse;
            tab[i].vie = 30 + rand() % 25;
            tab[i].taille = 2 + rand() % 4;

            /* on varie un peu la couleur */
            tab[i].r = r + (rand() % 60) - 30;
            tab[i].g = g + (rand() % 60) - 30;
            tab[i].b = b + (rand() % 60) - 30;
            if (tab[i].r < 0) tab[i].r = 0;
            if (tab[i].g < 0) tab[i].g = 0;
            if (tab[i].b < 0) tab[i].b = 0;
            if (tab[i].r > 255) tab[i].r = 255;
            if (tab[i].g > 255) tab[i].g = 255;
            if (tab[i].b > 255) tab[i].b = 255;
            n = n + 1;
        }
    }
}

/* Pour ajouter un popup de score */
void ajouter_popup(PopupScore* tab, int x, int y, int valeur)
{
    int i;
    for (i = 0; i < MAX_POPUPS; i++) {
        if (tab[i].active == 0) {
            tab[i].active = 1;
            tab[i].x = x;
            tab[i].y = y;
            tab[i].valeur = valeur;
            tab[i].vie = 60;
            tab[i].couleur = 0;
            return;
        }
    }
}

/* Init du boss */
void init_boss(Boss* b)
{
    b->x = LARGEUR / 2 - 60;
    b->y = 120;
    b->tx = 130;
    b->ty = 110;
    b->vie = 12;
    b->vie_max = 12;
    b->vx = 3.0;
    b->active = 1;
    b->compteur_tir = 0;
    b->frame = 0;
    b->compteur = 0;
    b->touche = 0;
}

/* Collision bulle / joueur (test des coordonnees comme en cours) */
int collision_bulle_joueur(Bulle* b, Joueur* j)
{
    if (b->x <= j->x + j->tx &&
        b->x + b->tx >= j->x &&
        b->y <= j->y + j->ty &&
        b->y + b->ty >= j->y) {
        return 1;
    }
    return 0;
}

/* Collision tir / bulle */
int collision_tir_bulle(Projectile* t, Bulle* b)
{
    if (t->x <= b->x + b->tx &&
        t->x + t->tx >= b->x &&
        t->y <= b->y + b->ty &&
        t->y + t->ty >= b->y) {
        return 1;
    }
    return 0;
}

/* Collision tir / boss */
int collision_tir_boss(Projectile* t, Boss* b)
{
    if (b->active == 0) return 0;
    if (t->x <= b->x + b->tx &&
        t->x + t->tx >= b->x &&
        t->y <= b->y + b->ty &&
        t->y + t->ty >= b->y) {
        return 1;
    }
    return 0;
}

/* Collision boss / joueur */
int collision_boss_joueur(Boss* b, Joueur* j)
{
    if (b->active == 0) return 0;
    if (b->x <= j->x + j->tx &&
        b->x + b->tx >= j->x &&
        b->y <= j->y + j->ty &&
        b->y + b->ty >= j->y) {
        return 1;
    }
    return 0;
}