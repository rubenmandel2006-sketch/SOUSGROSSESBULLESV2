#include "clavier.h"
#include <allegro.h>

/* Ca sert a bouger le perso */
void deplacer_joueur(Joueur* j)
{
    int bouge;
    bouge = 0;

    /* fleche droite */
    if (key[KEY_RIGHT]) {
        j->x = j->x + 15;
        j->direction = 0;
        bouge = 1;
    }

    /* fleche gauche */
    if (key[KEY_LEFT]) {
        j->x = j->x - 15;
        j->direction = 1;
        bouge = 1;
    }

    /* on anime que si on bouge */
    if (bouge == 1) {
        j->compteur = j->compteur + 1;
        if (j->compteur > 4) {
            j->frame = j->frame + 1;
            if (j->frame > 2) {
                j->frame = 0;
            }
            j->compteur = 0;
        }
    }

    /* on bloque sur les bords */
    if (j->x < 0) {
        j->x = 0;
    }
    if (j->x + j->tx > LARGEUR) {
        j->x = LARGEUR - j->tx;
    }
}

/* Pour le saut */
void gerer_saut(Joueur* j)
{
    /* on saute avec espace */
    if (key[KEY_SPACE] && j->saut == 0) {
        j->saut = 1;
        j->vy = -12.0;
    }

    /* la gravite */
    if (j->saut == 1) {
        j->y = j->y + (int)j->vy;
        j->vy = j->vy + 0.55;

        /* on retombe au sol */
        if (j->y >= SOL - j->ty) {
            j->y = SOL - j->ty;
            j->saut = 0;
            j->vy = 0;
        }
    }
}

/* Pour tirer */
void gerer_tir(Joueur* j, Projectile* tirs)
{
    static int dernier = 0;

    /* on tire avec Q */
    if (key[KEY_W] && dernier == 0) {
        ajouter_tir(tirs, j->x + j->tx / 2 - 4, j->y);
        dernier = 1;
    }

    /* on attend que la touche soit relachee */
    if (!key[KEY_W]) {
        dernier = 0;
    }
}
