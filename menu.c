#include "menu.h"
#include "init.h"
#include "affichage.h"
#include "entites.h"
#include "sauvegarde.h"
#include <allegro.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

/* Le menu utilise des etoiles pour son fond */
static Etoile* etoiles_menu = NULL;

/* Texte ombre utilitaire */
static void texte_o(int x, int y, const char* t, int r, int g, int b)
{
    textout_centre_ex(page, font, t, x + 2, y + 2, makecol(0, 0, 0), -1);
    textout_centre_ex(page, font, t, x, y, makecol(r, g, b), -1);
}

/* On dessine un fond stylise pour le menu */
static void fond_menu(void)
{
    int i, br;

    if (etoiles_menu == NULL) {
        etoiles_menu = creer_etoiles();
    }

    /* degrade vertical violet -> bleu nuit */
    for (i = 0; i < HAUTEUR; i++) {
        int t = i * 100 / HAUTEUR;
        hline(page, 0, i, LARGEUR,
              makecol(20 + t / 2, 10 + t / 4, 50 + t));
    }

    /* etoiles qui brillent */
    for (i = 0; i < MAX_ETOILES; i++) {
        br = 150 + (int)(105 * sin((g_tick + etoiles_menu[i].phase * 5) * 0.05));
        if (br < 100) br = 100;
        if (br > 255) br = 255;
        circlefill(page, etoiles_menu[i].x, etoiles_menu[i].y,
                   etoiles_menu[i].taille, makecol(br, br, br));
    }
}

/* Affichage du menu principal anime */
int menu_principal(void)
{
    int choix;
    int fini;
    int oy;

    choix = 1;
    fini = 0;

    while (key[KEY_ENTER]) { rest(10); }

    while (fini == 0) {
        fond_menu();

        /* gros titre qui flotte */
        oy = (int)(10 * sin(g_tick * 0.05));
        texte_o(LARGEUR / 2 + 1, 130 + oy, "SUPER  BULLES", 100, 220, 255);
        texte_o(LARGEUR / 2, 160 + oy, "* * *  v2  * * *", 255, 200, 100);

        /* les choix */
        if (choix == 1) texte_o(LARGEUR / 2, 290, "> 1. Lire les regles <", 255, 255, 100);
        else            texte_o(LARGEUR / 2, 290, "1. Lire les regles", 220, 220, 220);

        if (choix == 2) texte_o(LARGEUR / 2, 330, "> 2. Nouvelle partie <", 255, 255, 100);
        else            texte_o(LARGEUR / 2, 330, "2. Nouvelle partie", 220, 220, 220);

        if (choix == 3) texte_o(LARGEUR / 2, 370, "> 3. Reprendre une partie <", 255, 255, 100);
        else            texte_o(LARGEUR / 2, 370, "3. Reprendre une partie", 220, 220, 220);

        if (choix == 4) texte_o(LARGEUR / 2, 410, "> 4. Meilleurs scores <", 255, 255, 100);
        else            texte_o(LARGEUR / 2, 410, "4. Meilleurs scores", 220, 220, 220);

        if (choix == 5) texte_o(LARGEUR / 2, 450, "> 5. Quitter <", 255, 255, 100);
        else            texte_o(LARGEUR / 2, 450, "5. Quitter", 220, 220, 220);

        texte_o(LARGEUR / 2, 600, "FLECHES haut/bas pour choisir, ENTREE pour valider",
                180, 180, 200);

        afficher_ecran();

        /* clavier */
        if (key[KEY_DOWN]) {
            choix = choix + 1;
            if (choix > 5) choix = 1;
            rest(150);
        }
        if (key[KEY_UP]) {
            choix = choix - 1;
            if (choix < 1) choix = 5;
            rest(150);
        }
        if (key[KEY_ENTER]) fini = 1;

        rest(20);
    }

    return choix;
}

/* Saisie du pseudo */
void saisir_pseudo(char* pseudo)
{
    int i;
    int fini;
    char c;

    i = 0;
    fini = 0;
    pseudo[0] = '\0';

    while (key[KEY_ENTER]) { rest(10); }

    while (fini == 0) {
        fond_menu();

        texte_o(LARGEUR / 2, 250, "Entre ton pseudo :", 255, 255, 255);

        /* zone de saisie */
        rectfill(page, LARGEUR / 2 - 200, 320, LARGEUR / 2 + 200, 360, makecol(30, 30, 60));
        rect(page, LARGEUR / 2 - 200, 320, LARGEUR / 2 + 200, 360, makecol(255, 255, 255));
        texte_o(LARGEUR / 2, 333, pseudo, 255, 255, 100);

        /* curseur clignotant */
        if ((g_tick / 20) % 2 == 0 && i < 20) {
            int largeur_texte = i * 8;
            line(page,
                 LARGEUR / 2 + largeur_texte / 2 + 3, 328,
                 LARGEUR / 2 + largeur_texte / 2 + 3, 352,
                 makecol(255, 255, 255));
        }

        texte_o(LARGEUR / 2, 450, "ENTREE pour valider", 200, 200, 200);

        afficher_ecran();

        if (keypressed()) {
            c = readkey() & 0xff;
            if (c == 13 && i > 0) {
                fini = 1;
            } else if (c == 8 && i > 0) {
                i = i - 1;
                pseudo[i] = '\0';
            } else if (i < 20 && c >= 32 && c <= 126) {
                pseudo[i] = c;
                i = i + 1;
                pseudo[i] = '\0';
            }
        }
        rest(20);
    }
}

/* Affichage des regles */
void afficher_regles(void)
{
    int sortir;

    sortir = 0;
    while (key[KEY_ENTER]) { rest(10); }

    while (sortir == 0) {
        fond_menu();

        texte_o(LARGEUR / 2, 80, "REGLES DU JEU", 255, 220, 80);

        textout_ex(page, font, "- Detruis toutes les bulles pour gagner le niveau",
                   100, 160, makecol(255, 255, 255), -1);
        textout_ex(page, font, "- Une grosse bulle se divise en 2 plus petites",
                   100, 200, makecol(255, 255, 255), -1);
        textout_ex(page, font, "- Touche par une bulle ou par le boss = mort",
                   100, 240, makecol(255, 255, 255), -1);
        textout_ex(page, font, "- Termine avant la fin du temps !",
                   100, 280, makecol(255, 255, 255), -1);
        textout_ex(page, font, "- 3 niveaux + 1 BOSS final",
                   100, 320, makecol(255, 200, 100), -1);

        textout_ex(page, font, "Score :", 100, 380, makecol(100, 255, 200), -1);
        textout_ex(page, font, "  - Grosse bulle : 50 pts", 100, 410, makecol(255, 255, 255), -1);
        textout_ex(page, font, "  - Bulle moyenne : 100 pts", 100, 430, makecol(255, 255, 255), -1);
        textout_ex(page, font, "  - Petite bulle : 200 pts", 100, 450, makecol(255, 255, 255), -1);
        textout_ex(page, font, "  - Boss touche : 200 pts", 100, 470, makecol(255, 255, 255), -1);
        textout_ex(page, font, "  - Combo : multiplicateur si tu enchaines !", 100, 490, makecol(255, 200, 100), -1);
        textout_ex(page, font, "  - Bonus de temps a la fin du niveau", 100, 510, makecol(255, 255, 255), -1);

        textout_ex(page, font, "Commandes :", 100, 560, makecol(100, 200, 255), -1);
        textout_ex(page, font, "  Fleches : se deplacer    ESPACE : sauter    Q : tirer    ECHAP : quitter",
                   100, 590, makecol(255, 255, 255), -1);

        texte_o(LARGEUR / 2, 680, "Appuie sur ENTREE pour revenir", 200, 200, 200);

        afficher_ecran();

        if (key[KEY_ENTER]) sortir = 1;
        rest(20);
    }

    while (key[KEY_ENTER]) { rest(10); }
}

/* Affichage du top scores */
void afficher_top_scores(void)
{
    Score scores[MAX_SCORES];
    int n;
    int i;
    int sortir;
    char ligne[100];

    n = lire_top_scores(scores);

    sortir = 0;
    while (key[KEY_ENTER]) { rest(10); }

    while (sortir == 0) {
        fond_menu();

        texte_o(LARGEUR / 2, 100, "TOP SCORES", 255, 220, 80);
        texte_o(LARGEUR / 2, 140, "* * * * *", 100, 200, 255);

        if (n == 0) {
            texte_o(LARGEUR / 2, 350, "Aucun score pour l'instant", 200, 200, 200);
            texte_o(LARGEUR / 2, 380, "Joue une partie !", 200, 200, 200);
        } else {
            for (i = 0; i < n; i++) {
                sprintf(ligne, "%d.  %-20s   %d", i + 1, scores[i].pseudo, scores[i].score);
                if (i == 0) {
                    texte_o(LARGEUR / 2, 220 + i * 50, ligne, 255, 220, 50);
                } else if (i == 1) {
                    texte_o(LARGEUR / 2, 220 + i * 50, ligne, 200, 200, 200);
                } else if (i == 2) {
                    texte_o(LARGEUR / 2, 220 + i * 50, ligne, 200, 130, 80);
                } else {
                    texte_o(LARGEUR / 2, 220 + i * 50, ligne, 220, 220, 220);
                }
            }
        }

        texte_o(LARGEUR / 2, 680, "Appuie sur ENTREE pour revenir", 200, 200, 200);
        afficher_ecran();

        if (key[KEY_ENTER]) sortir = 1;
        rest(20);
    }

    while (key[KEY_ENTER]) { rest(10); }
}
