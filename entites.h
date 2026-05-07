#ifndef ENTITES_H
#define ENTITES_H

#include <allegro.h>

/* taille de l'ecran */
#define LARGEUR 1024
#define HAUTEUR 768

/* zone de jeu */
#define HAUT_HUD 70
#define BAS_HUD  710
#define SOL      BAS_HUD
#define PLAFOND  HAUT_HUD

/* tailles max pour les tableaux dynamiques */
#define MAX_BULLES     60
#define MAX_TIRS       30
#define MAX_PARTICULES 250
#define MAX_POPUPS     20
#define MAX_ETOILES    80

/* La structure du perso */
typedef struct {
    int x, y;
    int tx, ty;
    int vie;
    int direction;   /* 0 = droite, 1 = gauche */
    int saut;
    float vy;
    int frame;
    int compteur;
} Joueur;

/* La structure des bulles */
typedef struct {
    float x, y;
    int tx, ty;
    float vx, vy;
    int taille;      /* 0 = petite, 1 = moyenne, 2 = grosse */
    int active;
    int couleur;     /* pour varier les couleurs */
} Bulle;

/* La structure des tirs */
typedef struct {
    int x, y;
    int tx, ty;
    int active;
    int frame;      /* L'image de l'animation en cours (0, 1 ou 2) */
    int compteur;   /* Un timer pour contrôler la vitesse de l'animation */
} Projectile;

/* Le boss */
typedef struct {
    float x, y;
    int tx, ty;
    int vie;
    int vie_max;
    float vx;
    int active;
    int compteur_tir;
    int frame;
    int compteur;
    int touche;      /* compteur de flash quand touche */
} Boss;

/* Les particules d'effets */
typedef struct {
    float x, y;
    float vx, vy;
    int vie;
    int taille;
    int r, g, b;
    int active;
} Particule;

/* Les popups de score qui montent */
typedef struct {
    int x, y;
    int valeur;
    int vie;
    int active;
    int couleur;
} PopupScore;

/* Les petites etoiles du fond */
typedef struct {
    int x, y;
    int taille;
    int phase;       /* pour scintillement */
} Etoile;

/* Init du joueur */
void init_joueur(Joueur* j);

/* Creation des tableaux dynamiques avec malloc */
Bulle* creer_bulles(void);
Projectile* creer_tirs(void);
Particule* creer_particules(void);
PopupScore* creer_popups(void);
Etoile* creer_etoiles(void);
Boss* creer_boss(void);

/* On libere la memoire */
void detruire_bulles(Bulle* b);
void detruire_tirs(Projectile* t);
void detruire_particules(Particule* p);
void detruire_popups(PopupScore* p);
void detruire_etoiles(Etoile* e);
void detruire_boss(Boss* b);

/* Pour ajouter une bulle */
void ajouter_bulle(Bulle* tab, int x, int y, int taille, int dir, int couleur);

/* Pour ajouter un tir */
void ajouter_tir(Projectile* tab, int x, int y);

/* Pour ajouter des particules d'explosion */
void exploser_particules(Particule* tab, int x, int y, int r, int g, int b);

/* Pour ajouter un popup de score */
void ajouter_popup(PopupScore* tab, int x, int y, int valeur);

/* On met pour les collisions */
int collision_bulle_joueur(Bulle* b, Joueur* j);
int collision_tir_bulle(Projectile* t, Bulle* b);
int collision_tir_boss(Projectile* t, Boss* b);
int collision_boss_joueur(Boss* b, Joueur* j);

/* Init du boss */
void init_boss(Boss* b);

#endif