#include "affichage.h"
#include "init.h"
#include <allegro.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
/* Fonction magique pour écrire en GROS sans fichier de police externe */
static void texte_centre_geant(int x, int y, const char* t, int r, int g, int b, float echelle)
{
    int largeur_normale = strlen(t) * 8; /* Une lettre fait 8 pixels de large */
    int hauteur_normale = 8;             /* Une lettre fait 8 pixels de haut */
    int nouvelle_largeur = (int)(largeur_normale * echelle);
    int nouvelle_hauteur = (int)(hauteur_normale * echelle);

    /* On cree une petite image temporaire transparente (magenta) */
    BITMAP* temp = create_bitmap(largeur_normale + 2, hauteur_normale + 2);
    clear_to_color(temp, makecol(255, 0, 255));

    /* On ecrit le texte avec l'ombre sur cette petite image */
    textout_ex(temp, font, t, 1, 1, makecol(0, 0, 0), -1);
    textout_ex(temp, font, t, 0, 0, makecol(r, g, b), -1);

    /* On l'affiche sur l'ecran en l'etirant (stretch_sprite s'occupe de la transparence) */
    stretch_sprite(page, temp, x - (nouvelle_largeur / 2), y - (nouvelle_hauteur / 2), nouvelle_largeur, nouvelle_hauteur);

    /* On libere la memoire */
    destroy_bitmap(temp);
}
/* tick pour les animations */
int g_tick = 0;

/* compteur de shake */
int g_shake = 0;

/* On declenche un shake */
void declencher_shake(int force)
{
    if (force > g_shake) {
        g_shake = force;
    }
}

/* Texte avec une ombre noire pour faire pro */
static void texte_ombre(int x, int y, const char* t, int r, int g, int b)
{
    textout_ex(page, font, t, x + 2, y + 2, makecol(0, 0, 0), -1);
    textout_ex(page, font, t, x, y, makecol(r, g, b), -1);
}

/* Texte centre avec ombre */
static void texte_centre_ombre(int x, int y, const char* t, int r, int g, int b)
{
    textout_centre_ex(page, font, t, x + 2, y + 2, makecol(0, 0, 0), -1);
    textout_centre_ex(page, font, t, x, y, makecol(r, g, b), -1);
}

/* Degrade vertical : on dessine ligne par ligne */
static void degrade_vertical(int y1, int y2, int r1, int g1, int b1, int r2, int g2, int b2)
{
    int y;
    int r, g, b;
    float t;

    for (y = y1; y < y2; y++) {
        t = (float)(y - y1) / (float)(y2 - y1);
        r = (int)(r1 + (r2 - r1) * t);
        g = (int)(g1 + (g2 - g1) * t);
        b = (int)(b1 + (b2 - b1) * t);
        hline(page, 0, y, LARGEUR, makecol(r, g, b));
    }
}

/* FIX : Dessin proportionnel du fond pour éviter d'écraser l'image */
static void dessiner_fond_proportionnel(BITMAP* bmp)
{
    float ratio_w = (float)LARGEUR / bmp->w;
    float ratio_h = (float)HAUTEUR / bmp->h;
    float ratio = (ratio_w > ratio_h) ? ratio_w : ratio_h;
    int new_w = bmp->w * ratio;
    int new_h = bmp->h * ratio;
    int offset_x = (LARGEUR - new_w) / 2;
    int offset_y = (HAUTEUR - new_h) / 2;
    stretch_blit(bmp, page, 0, 0, bmp->w, bmp->h, offset_x, offset_y, new_w, new_h);
}

/* Affichage du fond avec etoiles qui scintillent */
void afficher_fond(int niveau, Etoile* etoiles)
{
    int i;
    int br;

    /* si on a une image on l'utilise avec calcul du ratio, sinon degrade selon le niveau */
    if (fond != NULL) {
        dessiner_fond_proportionnel(fond);
    } else {
        if (niveau == 1) {
            degrade_vertical(0, HAUTEUR, 30, 60, 130, 80, 180, 220);
        } else if (niveau == 2) {
            degrade_vertical(0, HAUTEUR, 70, 30, 100, 220, 100, 60);
        } else if (niveau == 3) {
            degrade_vertical(0, HAUTEUR, 20, 30, 70, 100, 60, 200);
        } else {
            /* niveau boss : rouge sombre */
            degrade_vertical(0, HAUTEUR, 60, 10, 30, 130, 30, 50);
        }
    }

    /* etoiles qui scintillent */
    for (i = 0; i < MAX_ETOILES; i++) {
        br = 150 + (int)(105 * sin((g_tick + etoiles[i].phase * 5) * 0.05));
        if (br < 100) br = 100;
        if (br > 255) br = 255;
        circlefill(page, etoiles[i].x, etoiles[i].y, etoiles[i].taille, makecol(br, br, br));
    }

    /* sol stylise au niveau du SOL */
    rectfill(page, 0, SOL, LARGEUR, SOL + 6, makecol(30, 30, 50));
    rectfill(page, 0, SOL + 6, LARGEUR, BAS_HUD, makecol(50, 30, 70));
}

/* Affichage du joueur */
void afficher_joueur(Joueur* j)
{
    BITMAP* sprite;
    int i;
    sprite = NULL;
    if (key[KEY_Q] || key[KEY_W] || key[KEY_X]) {
        if (j->direction == 0) {
            sprite = saut_droite[0]; /* sd0.bmp */
        } else {
            sprite = saut_gauche[0]; /* sg0.bmp */
        }
    }
    /* 2. Sinon, est-ce qu'on saute ? */
    else if (j->saut == 1) {
        if (j->direction == 0) {
            sprite = saut_droite[j->frame % 2];
        } else {
            sprite = saut_gauche[j->frame % 2];
        }

    } else {
        if (j->direction == 0) {
            sprite = marche_droite[j->frame];
        } else {
            sprite = marche_gauche[j->frame];
        }
    }

    /* FIX : on utilise stretch_sprite au lieu de draw_sprite pour aligner avec les hitboxes */
    if (sprite != NULL) {
        stretch_sprite(page, sprite, j->x, j->y, j->tx, j->ty);
    } else {
        allegro_message("Image astronaute manquante !");
        /* On ferme le programme*/
        exit(EXIT_FAILURE);
    }
    /* DEBUG */
    {
        /*int marge_x = 12;
        int marge_y = 15;
        rect(page, j->x + marge_x, j->y + marge_y,
             j->x + j->tx - marge_x, j->y + j->ty - marge_y, makecol(255, 0, 0));*/
    }
}

/* Affichage des bulles avec un highlight stylise */
void afficher_bulles(Bulle* b)
{
    int i;
    int x, y, r;
    int cr, cg, cb;

    for (i = 0; i < MAX_BULLES; i++) {
        if (b[i].active == 1) {
            if (bulles_img[b[i].taille] != NULL) {
                /* FIX : stretch_sprite pour les bulles */
                stretch_sprite(page, bulles_img[b[i].taille], (int)b[i].x, (int)b[i].y, b[i].tx, b[i].ty);
            } else {
                /* on dessine une vraie belle bulle */
                x = (int)b[i].x + b[i].tx / 2;
                y = (int)b[i].y + b[i].ty / 2;
                r = b[i].tx / 2;

                /* couleur de base selon couleur stockee */
                if (b[i].couleur == 0) { cr = 230; cg = 80;  cb = 80;  }
                else if (b[i].couleur == 1) { cr = 80;  cg = 200; cb = 90;  }
                else if (b[i].couleur == 2) { cr = 80;  cg = 130; cb = 230; }
                else { cr = 230; cg = 200; cb = 60; }

                /* ombre */
                circlefill(page, x + 3, y + 3, r, makecol(0, 0, 0));
                /* corps */
                circlefill(page, x, y, r, makecol(cr, cg, cb));
                /* contour */
                circle(page, x, y, r, makecol(255, 255, 255));
                /* highlight (petit reflet) */
                circlefill(page, x - r / 3, y - r / 3, r / 4, makecol(255, 255, 255));
            }
            /* --- DEBUG HITBOX --- */
            //rect(page, (int)b[i].x, (int)b[i].y,
                 //(int)b[i].x + b[i].tx, (int)b[i].y + b[i].ty, makecol(0, 255, 0));
        }
    }
}

/* Affichage des tirs avec sprites animés */
void afficher_tirs(Projectile* t)
{
    int i;
    int cx;
    for (i = 0; i < MAX_TIRS; i++) {
        if (t[i].active == 1) {
            if (tir_img[t[i].frame] != NULL) {
                /* Si l'image existe, on dessine le sprite animé à la bonne taille */
                stretch_sprite(page, tir_img[t[i].frame], t[i].x, t[i].y, t[i].tx, t[i].ty);
            } else {
                /* Coeur du tir (secours si l'image n'est pas trouvée) */
                cx = t[i].x + t[i].tx / 2;
                rectfill(page, cx - 1, t[i].y, cx + 1, t[i].y + t[i].ty + 6, makecol(255, 255, 0));
                rectfill(page, t[i].x, t[i].y, t[i].x + t[i].tx, t[i].y + t[i].ty, makecol(255, 200, 0));
                circlefill(page, cx, t[i].y, t[i].tx / 2, makecol(255, 255, 200));
            }
            /* --- DEBUG HITBOX --- */
            //rect(page, t[i].x, t[i].y,
                 //t[i].x + t[i].tx, t[i].y + t[i].ty, makecol(0, 100, 255));
        }
    }
}

/* Affichage des particules */
void afficher_particules(Particule* p)
{
    int i;
    int taille;
    for (i = 0; i < MAX_PARTICULES; i++) {
        if (p[i].active == 1) {
            /* on diminue la taille avec la vie */
            taille = p[i].taille * p[i].vie / 50;
            if (taille < 1) taille = 1;
            circlefill(page, (int)p[i].x, (int)p[i].y, taille, makecol(p[i].r, p[i].g, p[i].b));
        }
    }
}

/* Affichage des popups de score qui montent */
void afficher_popups(PopupScore* p)
{
    int i;
    char texte[20];
    for (i = 0; i < MAX_POPUPS; i++) {
        if (p[i].active == 1) {
            sprintf(texte, "+%d", p[i].valeur);
            /* couleur selon valeur */
            if (p[i].valeur >= 200) {
                texte_centre_ombre(p[i].x, p[i].y, texte, 255, 100, 200);
            } else if (p[i].valeur >= 100) {
                texte_centre_ombre(p[i].x, p[i].y, texte, 255, 220, 50);
            } else {
                texte_centre_ombre(p[i].x, p[i].y, texte, 255, 255, 255);
            }
        }
    }
}

/* Affichage du boss avec yeux mechants */
void afficher_boss(Boss* b)
{
    int cx, cy;
    int rouge;

    if (b->active == 0) return;

    cx = (int)b->x + b->tx / 2;
    cy = (int)b->y + b->ty / 2;

    /* flash rouge si vient d'etre touche */
    rouge = 0;
    if (b->touche > 0) rouge = 100;

    if (boss_img != NULL) {
        /* FIX : stretch_sprite pour le boss */
        stretch_sprite(page, boss_img, (int)b->x, (int)b->y, b->tx, b->ty);
    } else {
        /* corps en grosse bulle violette / rouge */
        circlefill(page, cx + 4, cy + 4, b->tx / 2, makecol(0, 0, 0));
        circlefill(page, cx, cy, b->tx / 2, makecol(120 + rouge, 30, 150 - rouge));
        circle(page, cx, cy, b->tx / 2, makecol(255, 200, 255));

        /* deux gros yeux */
        circlefill(page, cx - 25, cy - 10, 12, makecol(255, 255, 255));
        circlefill(page, cx + 25, cy - 10, 12, makecol(255, 255, 255));
        circlefill(page, cx - 25, cy - 10, 6, makecol(0, 0, 0));
        circlefill(page, cx + 25, cy - 10, 6, makecol(0, 0, 0));
        /* point lumineux dans les yeux */
        circlefill(page, cx - 23, cy - 12, 2, makecol(255, 255, 255));
        circlefill(page, cx + 27, cy - 12, 2, makecol(255, 255, 255));

        /* bouche mechante */
        line(page, cx - 18, cy + 18, cx, cy + 10, makecol(0, 0, 0));
        line(page, cx, cy + 10, cx + 18, cy + 18, makecol(0, 0, 0));
    }
}

/* Barre de vie du boss */
void afficher_barre_boss(Boss* b)
{
    int largeur_barre;
    int x1, y1;

    if (b->active == 0) return;

    largeur_barre = (b->vie * 300) / b->vie_max;

    x1 = LARGEUR / 2 - 150;
    y1 = HAUT_HUD + 5;

    /* fond */
    rectfill(page, x1 - 2, y1 - 2, x1 + 302, y1 + 16, makecol(0, 0, 0));
    rectfill(page, x1, y1, x1 + 300, y1 + 14, makecol(60, 60, 60));

    /* barre */
    if (largeur_barre > 0) {
        rectfill(page, x1, y1, x1 + largeur_barre, y1 + 14, makecol(220, 30, 30));
    }
    /* contour */
    rect(page, x1 - 1, y1 - 1, x1 + 301, y1 + 15, makecol(255, 255, 255));

    /* texte */
    texte_centre_ombre(LARGEUR / 2, y1 + 18, "BOSS", 255, 200, 200);
}

/* Le HUD du haut (score, temps, niveau, combo) */
void afficher_hud(char* pseudo, int score, int temps, int niveau, int combo)
{
    char texte[100];
    int largeur_temps;
    int couleur_temps_r, couleur_temps_g, couleur_temps_b;

    /* bandeau du haut avec degrade */
    rectfill(page, 0, 0, LARGEUR, HAUT_HUD, makecol(15, 15, 30));
    rectfill(page, 0, HAUT_HUD - 4, LARGEUR, HAUT_HUD, makecol(80, 100, 200));

    /* pseudo */
    sprintf(texte, "Joueur: %s", pseudo);
    texte_ombre(20, 15, texte, 255, 255, 255);

    /* niveau */
    sprintf(texte, "Niveau %d", niveau);
    texte_ombre(20, 40, texte, 255, 220, 50);

    /* score (au centre) */
    sprintf(texte, "SCORE  %06d", score);
    texte_centre_ombre(LARGEUR / 2, 15, texte, 100, 255, 100);

    /* combo si > 1 */
    if (combo > 1) {
        sprintf(texte, "x%d  COMBO !", combo);
        texte_centre_ombre(LARGEUR / 2, 40, texte, 255, 100, 50);
    }

    /* temps : barre coloree */
    largeur_temps = temps * 200 / 60;
    if (largeur_temps < 0) largeur_temps = 0;
    if (largeur_temps > 200) largeur_temps = 200;

    /* couleur du temps : vert -> jaune -> rouge */
    if (temps > 30) {
        couleur_temps_r = 50; couleur_temps_g = 220; couleur_temps_b = 50;
    } else if (temps > 15) {
        couleur_temps_r = 230; couleur_temps_g = 200; couleur_temps_b = 30;
    } else {
        couleur_temps_r = 230; couleur_temps_g = 50; couleur_temps_b = 50;
    }

    /* fond de barre */
    rectfill(page, LARGEUR - 230, 22, LARGEUR - 25, 38, makecol(50, 50, 50));
    /* barre */
    rectfill(page, LARGEUR - 230, 22, LARGEUR - 230 + largeur_temps, 38,
             makecol(couleur_temps_r, couleur_temps_g, couleur_temps_b));
    /* contour */
    rect(page, LARGEUR - 231, 21, LARGEUR - 24, 39, makecol(255, 255, 255));

    sprintf(texte, "TEMPS %02d", temps);
    texte_ombre(LARGEUR - 220, 5, texte, 255, 255, 255);

    /* bandeau du bas */
    rectfill(page, 0, BAS_HUD, LARGEUR, HAUTEUR, makecol(15, 15, 30));
    rectfill(page, 0, BAS_HUD, LARGEUR, BAS_HUD + 4, makecol(80, 100, 200));
    texte_centre_ombre(LARGEUR / 2, BAS_HUD + 18,
                       "FLECHES : bouger    ESPACE : sauter    Q : tirer    ECHAP : quitter",
                       200, 200, 220);
}

/* Affichage : on copie le double buffer sur l'ecran avec shake */
void afficher_ecran(void)
{
    int dx, dy;

    g_tick = g_tick + 1;

    if (g_shake > 0) {
        dx = (rand() % (g_shake * 2 + 1)) - g_shake;
        dy = (rand() % (g_shake * 2 + 1)) - g_shake;
        clear_to_color(screen, makecol(0, 0, 0));
        blit(page, screen, 0, 0, dx, dy, LARGEUR, HAUTEUR);
        g_shake = g_shake - 1;
    } else {
        blit(page, screen, 0, 0, 0, 0, LARGEUR, HAUTEUR);
    }
}
/* Ecran victoire stylise */
void afficher_victoire(int score)
{
    char texte[100];
    int taille;
    int sortir;

    sortir = 0;
    while (key[KEY_ENTER]) { rest(10); }

    while (sortir == 0) {
        /* On dessine toujours le joli fond en degrade d'abord */
        degrade_vertical(0, HAUTEUR, 20, 30, 80, 60, 180, 80);

        /* Et on dessine l'image de victoire par-dessus avec transparence (stretch_sprite) */
        if (img_victoire != NULL) {
            stretch_sprite(page, img_victoire, LARGEUR/4, HAUTEUR/4, LARGEUR/2, HAUTEUR/2);
        }

        /* gros titre qui pulse */
        taille = 1 + (g_tick % 60) / 30;
        (void)taille;
        texte_centre_ombre(LARGEUR / 2 + 1, HAUTEUR / 2 - 100 + (int)(8 * sin(g_tick * 0.08)),
                           "*** VICTOIRE ! ***", 255, 220, 50);
        texte_centre_ombre(LARGEUR / 2, HAUTEUR / 2 - 30, "Tu as vaincu le BOSS !", 255, 255, 255);

        sprintf(texte, "Score final : %d", score);
        texte_centre_ombre(LARGEUR / 2, HAUTEUR / 2 + 10, texte, 100, 255, 100);

        texte_centre_ombre(LARGEUR / 2, HAUTEUR - 80,
                           "Appuie sur ENTREE pour revenir au menu", 200, 200, 200);

        afficher_ecran();
        if (key[KEY_ENTER]) sortir = 1;
        rest(20);
    }

    while (key[KEY_ENTER]) { rest(10); }
}

/* Ecran defaite */
void afficher_defaite(int score)
{
    char texte[100];
    int sortir;

    sortir = 0;
    while (key[KEY_ENTER]) { rest(10); }

    while (sortir == 0) {
        /* On dessine le fond en degrade d'abord */
        degrade_vertical(0, HAUTEUR, 60, 10, 10, 130, 20, 30);

        /* Et on dessine l'image de defaite par-dessus avec transparence (stretch_sprite) */
        if (img_defaite != NULL) {
            stretch_sprite(page, img_defaite, LARGEUR/4, HAUTEUR/4, LARGEUR/2, HAUTEUR/2);
        }

        sprintf(texte, "Score : %d", score);
        texte_centre_ombre(LARGEUR / 2, HAUTEUR - 150, texte, 255, 200, 100);

        texte_centre_ombre(LARGEUR / 2, HAUTEUR - 100,
                           "Appuie sur ENTREE pour revenir au menu", 200, 200, 200);

        afficher_ecran();
        if (key[KEY_ENTER]) sortir = 1;
        rest(20);
    }

    while (key[KEY_ENTER]) { rest(10); }
}

/* Affichage du gros chiffre du decompte */
void afficher_decompte(int chiffre)
{
    char texte[10];
    sprintf(texte, "%d", chiffre);

    /* On affiche le chiffre 8 fois plus gros ! (échelle = 8.0) */
    texte_centre_geant(LARGEUR / 2, HAUTEUR / 2, texte, 255, 255, 0, 8.0);

    /* On affiche "PRET ?" 3 fois plus gros ! (échelle = 3.0) */
    texte_centre_geant(LARGEUR / 2, HAUTEUR / 2 + 60, "PRET ?", 255, 255, 255, 3.0);
}