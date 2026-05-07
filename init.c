#include "init.h"
#include <time.h>
#include <stdlib.h>

/* le double buffer */
BITMAP* page = NULL;

/* le fond */
BITMAP* fond = NULL;

/* victoire et defaite */
BITMAP* img_victoire = NULL;
BITMAP* img_defaite = NULL;

/* sprites du perso */
BITMAP* marche_droite[3];
BITMAP* marche_gauche[3];
BITMAP* saut_haut[3];
BITMAP* saut_droite[2];
BITMAP* saut_gauche[2];

/* sprites des bulles */
BITMAP* bulles_img[3];

/* sprites du tir */
BITMAP* tir_img[3];

/* sprite du boss */
BITMAP* boss_img = NULL;

/* On lance Allegro */
void init_allegro(void)
{
    allegro_init();
    install_keyboard();
    install_mouse();
    install_timer();

    /* FIX : Utilisation de la profondeur des couleurs du bureau pour éviter les bugs graphiques */
    set_color_depth(desktop_color_depth());

    if(set_gfx_mode(GFX_AUTODETECT_WINDOWED, LARGEUR, HAUTEUR, 0, 0) != 0) {
        allegro_message("problème mode graphique");
        allegro_exit();
        exit(EXIT_FAILURE);
    }

    /* on cree le double buffer */
    page = create_bitmap(LARGEUR, HAUTEUR);
    clear_bitmap(page);

    /* on initialise le random */
    srand((unsigned)time(NULL));
}

/* Petit utilitaire : on met 0 partout au depart */
static void mettre_zero(void)
{
    int i;
    fond = NULL;
    img_victoire = NULL;
    img_defaite = NULL;
    boss_img = NULL;
    for (i = 0; i < 3; i++) {
        marche_droite[i] = NULL;
        marche_gauche[i] = NULL;
        saut_haut[i] = NULL;
        bulles_img[i] = NULL;
        tir_img[i] = NULL; /* Initialisation à NULL */
    }
    for (i = 0; i < 2; i++) {
        saut_droite[i] = NULL;
        saut_gauche[i] = NULL;
    }
}

/* On charge les images */
void charger_images(void)
{
    mettre_zero();

    /* le fond */
    fond = load_bitmap("images/fond.bmp", NULL);

    /* victoire et defaite */
    img_victoire = load_bitmap("images/victoire.bmp", NULL);
    img_defaite = load_bitmap("images/defaite.bmp", NULL);

    /* marche droite */
    marche_droite[0] = load_bitmap("images/md0.bmp", NULL);
    marche_droite[1] = load_bitmap("images/md1.bmp", NULL);
    marche_droite[2] = load_bitmap("images/md2.bmp", NULL);

    /* marche gauche */
    marche_gauche[0] = load_bitmap("images/mg0.bmp", NULL);
    marche_gauche[1] = load_bitmap("images/mg1.bmp", NULL);
    marche_gauche[2] = load_bitmap("images/mg2.bmp", NULL);

    /* saut haut */
    saut_haut[0] = load_bitmap("images/sh0.bmp", NULL);
    saut_haut[1] = load_bitmap("images/sh1.bmp", NULL);
    saut_haut[2] = load_bitmap("images/sh2.bmp", NULL);

    /* saut droite */
    saut_droite[0] = load_bitmap("images/sd0.bmp", NULL);
    saut_droite[1] = load_bitmap("images/sd1.bmp", NULL);

    /* saut gauche */
    saut_gauche[0] = load_bitmap("images/sg0.bmp", NULL);
    saut_gauche[1] = load_bitmap("images/sg1.bmp", NULL);

    /* les bulles */
    bulles_img[0] = load_bitmap("images/bulle_p.bmp", NULL);
    bulles_img[1] = load_bitmap("images/bulle_m.bmp", NULL);
    bulles_img[2] = load_bitmap("images/bulle_g.bmp", NULL);

    /* les tirs (animation en 3 images) */
    tir_img[0] = load_bitmap("images/tir0.bmp", NULL);
    tir_img[1] = load_bitmap("images/tir1.bmp", NULL);
    tir_img[2] = load_bitmap("images/tir2.bmp", NULL);

    /* le boss */
    boss_img = load_bitmap("images/boss.bmp", NULL);
}

/* On libere une image si elle existe */
static void liberer(BITMAP** b)
{
    if (*b != NULL) {
        destroy_bitmap(*b);
        *b = NULL;
    }
}

/* On libere toutes les images */
void liberer_images(void)
{
    int i;
    liberer(&page);
    liberer(&fond);
    liberer(&img_victoire);
    liberer(&img_defaite);
    liberer(&boss_img);

    for (i = 0; i < 3; i++) {
        liberer(&marche_droite[i]);
        liberer(&marche_gauche[i]);
        liberer(&saut_haut[i]);
        liberer(&bulles_img[i]);
        liberer(&tir_img[i]); /* Libération de la mémoire du tir */
    }
    for (i = 0; i < 2; i++) {
        liberer(&saut_droite[i]);
        liberer(&saut_gauche[i]);
    }
}