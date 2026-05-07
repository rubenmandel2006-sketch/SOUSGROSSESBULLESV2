#include "jeu.h"
#include "init.h"
#include "clavier.h"
#include "affichage.h"
#include "sauvegarde.h"
#include <allegro.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Combien de points pour une bulle selon sa taille */
static int points_bulle(int taille)
{
    if (taille == 2) return 50;
    if (taille == 1) return 100;
    return 200;
}

/* Pour mettre les bulles au depart selon le niveau */
/* Pour mettre les bulles au depart selon le niveau */
void init_bulles_niveau(Bulle* b, int niveau)
{
    int i;
    int nb_meteores = 0;
    int espacement_y = 400; /* La distance en hauteur entre chaque meteorite */

    /* on remet a 0 toutes les bulles */
    for (i = 0; i < MAX_BULLES; i++) {
        b[i].active = 0;
    }

    /* 1. ON CHOISIT COMBIEN ON EN VEUT SELON LE NIVEAU */
    if (niveau == 1) {
        nb_meteores = 5;
        espacement_y = 500; /* Assez espacées pour un début tranquille */
    }
    else if (niveau == 2) {
        nb_meteores = 10;
        espacement_y = 400; /* Un peu plus rapprochées */
    }
    else if (niveau == 3) {
        nb_meteores = 15;
        espacement_y = 300; /* Pluie dense ! */
    }

    // Bulles dans ciel
    for (i = 0; i < nb_meteores; i++) {

        /* Position aléatoire */
        int pos_x = 50 + rand() % (LARGEUR - 100);

        /* Position Y : on les empile de plus en plus haut dans le ciel */
        /* La 1ère sera à 80, la 2ème à -320, la 3ème à -720, etc. */
        int pos_y = 80 - (i * espacement_y);

        /* Taille : on choisit de faire surtout des Grosses (2), mais parfois des moyennes (1) */
        int taille = 2;
        if (rand() % 3 == 0) { /* 1 chance sur 3 d'être moyenne */
            taille = 1;
        }

        /* Direction et couleur aléatoires */
        int direction = rand() % 2;
        int couleur = rand() % 4;

        /* On l'ajoute au jeu ! */
        ajouter_bulle(b, pos_x, pos_y, taille, direction, couleur);
    }
}

/* Compte les bulles encore actives */
int compter_bulles(Bulle* b)
{
    int i;
    int n;
    n = 0;
    for (i = 0; i < MAX_BULLES; i++) {
        if (b[i].active == 1) {
            n = n + 1;
        }
    }
    return n;
}

/* Pour faire bouger les bulles */
void bouger_bulles(Bulle* b)
{
    int i;
    for (i = 0; i < MAX_BULLES; i++) {
        if (b[i].active == 1) {
            b[i].x = b[i].x + b[i].vx;
            b[i].y = b[i].y + b[i].vy;

            /* gravite */
            b[i].vy = b[i].vy + 0.22;

            if (b[i].vy > 12) {
                b[i].vy = 12;
            }

            /* rebond mur gauche / droite */
            if (b[i].x < 0) {
                b[i].x = 0;
                b[i].vx = -b[i].vx;
            }
            if (b[i].x + b[i].tx > LARGEUR) {
                b[i].x = LARGEUR - b[i].tx;
                b[i].vx = -b[i].vx;
            }

            if (b[i].y < PLAFOND && b[i].y > 0 && b[i].vy < 0) {
                b[i].y = PLAFOND;
                b[i].vy = -b[i].vy;
            }

            /* rebond sol */
            if (b[i].y + b[i].ty > SOL) {
                b[i].y = SOL - b[i].ty;
                if (b[i].taille == 0) b[i].vy = -15;
                if (b[i].taille == 1) b[i].vy = -14;
                if (b[i].taille == 2) b[i].vy = -13;
            }
        }
    }
}

/* Pour faire bouger les tirs vers le haut et gérer l'animation */
void bouger_tirs(Projectile* t)
{
    int i;
    for (i = 0; i < MAX_TIRS; i++) {
        if (t[i].active == 1) {
            t[i].y = t[i].y - 10;

            /* Gestion de l'animation du tir */
            t[i].compteur = t[i].compteur + 1;
            if (t[i].compteur > 3) { /* Change de frame tous les 3 cycles pour ne pas aller trop vite */
                t[i].compteur = 0;
                t[i].frame = t[i].frame + 1;
                if (t[i].frame > 2) {
                    t[i].frame = 0; /* Revient à la première frame */
                }
            }

            if (t[i].y < 0) {
                t[i].active = 0;
            }
        }
    }
}

/* Pour faire bouger les particules */
void bouger_particules(Particule* p)
{
    int i;
    for (i = 0; i < MAX_PARTICULES; i++) {
        if (p[i].active == 1) {
            p[i].x = p[i].x + p[i].vx;
            p[i].y = p[i].y + p[i].vy;
            p[i].vy = p[i].vy + 0.18;
            p[i].vie = p[i].vie - 1;
            if (p[i].vie <= 0) {
                p[i].active = 0;
            }
        }
    }
}

/* Pour faire bouger les popups (qui montent) */
void bouger_popups(PopupScore* p)
{
    int i;
    for (i = 0; i < MAX_POPUPS; i++) {
        if (p[i].active == 1) {
            p[i].y = p[i].y - 1;
            p[i].vie = p[i].vie - 1;
            if (p[i].vie <= 0) {
                p[i].active = 0;
            }
        }
    }
}

/* Couleur d'une bulle pour les particules */
static void couleur_bulle(int c, int* r, int* g, int* bl)
{
    if (c == 0) { *r = 230; *g = 80;  *bl = 80;  }
    else if (c == 1) { *r = 80;  *g = 200; *bl = 90;  }
    else if (c == 2) { *r = 80;  *g = 130; *bl = 230; }
    else { *r = 230; *g = 200; *bl = 60; }
}

/* On gere les collisions tirs / bulles avec gestion du score et du combo */
void gerer_collisions(Projectile* t, Bulle* b, Particule* part,
                      PopupScore* pop, int* score, int* combo, int* tick_combo)
{
    int i, j;
    int x, y, taille, couleur;
    int gain;
    int r, g, bl;

    for (i = 0; i < MAX_TIRS; i++) {
        if (t[i].active == 1) {
            for (j = 0; j < MAX_BULLES; j++) {
                if (b[j].active == 1) {
                    if (collision_tir_bulle(&t[i], &b[j]) == 1) {
                        /* on tue le tir */
                        t[i].active = 0;

                        /* on retient les infos de la bulle */
                        x = (int)b[j].x + b[j].tx / 2;
                        y = (int)b[j].y + b[j].ty / 2;
                        taille = b[j].taille;
                        couleur = b[j].couleur;

                        /* on tue la bulle */
                        b[j].active = 0;

                        /* on augmente le combo */
                        *combo = *combo + 1;
                        if (*combo > 10) *combo = 10;
                        *tick_combo = 90;  /* ~1.5s */

                        /* score avec multiplicateur */
                        gain = points_bulle(taille) * (*combo);
                        *score = *score + gain;

                        /* popup */
                        ajouter_popup(pop, x, y, gain);

                        /* particules de la couleur de la bulle */
                        couleur_bulle(couleur, &r, &g, &bl);
                        exploser_particules(part, x, y, r, g, bl);

                        /* petit shake */
                        declencher_shake(2);

                        /* division en 2 si pas la plus petite */
                        if (taille > 0) {
                            ajouter_bulle(b, x - 10, y, taille - 1, 0, couleur);
                            ajouter_bulle(b, x + 10, y, taille - 1, 1, couleur);
                        }

                        /* on n'attaque qu'une bulle par tir */
                        break;
                    }
                }
            }
        }
    }
}

/* Bouger le boss */
void bouger_boss(Boss* b, Bulle* bulles)
{
    float vitesse_max;

    if (b->active == 0) return;

    /* plus la vie diminue plus il va vite */
    vitesse_max = 3.0 + (float)(b->vie_max - b->vie) * 0.7;

    /* il bouge en zig zag */
    b->x = b->x + b->vx;
    if (b->vx > 0 && b->vx < vitesse_max) b->vx = vitesse_max;
    if (b->vx < 0 && b->vx > -vitesse_max) b->vx = -vitesse_max;

    /* mouvement vertical sinusoidal */
    b->y = 120 + (int)(40 * sin(b->compteur * 0.04));
    b->compteur = b->compteur + 1;

    /* rebond sur les bords */
    if (b->x < 30) {
        b->x = 30;
        b->vx = vitesse_max;
    }
    if (b->x + b->tx > LARGEUR - 30) {
        b->x = LARGEUR - 30 - b->tx;
        b->vx = -vitesse_max;
    }

    /* il crache des bulles de temps en temps */
    b->compteur_tir = b->compteur_tir + 1;
    if (b->compteur_tir > 90) {
        ajouter_bulle(bulles, (int)b->x + b->tx / 2 - 20,
                      (int)b->y + b->ty, 1, rand() % 2, rand() % 4);
        b->compteur_tir = 0;
    }

    /* on diminue le flash de touche */
    if (b->touche > 0) b->touche = b->touche - 1;
}

/* La boucle d'un niveau classique */
int jouer_niveau(char* pseudo, int niveau, int* score)
{
    Joueur joueur;
    Bulle* bulles;
    Projectile* tirs;
    Particule* particules;
    PopupScore* popups;
    Etoile* etoiles;
    int temps;
    int compteur_temps;
    int gagne;
    int perdu;
    int echap;
    int i;
    int combo;
    int tick_combo;
    int bonus_temps;

    /* init */
    init_joueur(&joueur);
    bulles = creer_bulles();
    tirs = creer_tirs();
    particules = creer_particules();
    popups = creer_popups();
    etoiles = creer_etoiles();
    init_bulles_niveau(bulles, niveau);

    temps = 60;
    compteur_temps = 0;
    gagne = 0;
    perdu = 0;
    echap = 0;
    combo = 0;
    tick_combo = 0;

    /* petit decompte au debut */
    for (i = 3; i > 0; i--) {
        afficher_fond(niveau, etoiles);
        afficher_hud(pseudo, *score, temps, niveau, 1);
        afficher_joueur(&joueur);
        afficher_bulles(bulles);
        afficher_decompte(i);
        afficher_ecran();
        rest(700);
    }

    /* boucle principale du niveau */
    while (!key[KEY_ESC] && gagne == 0 && perdu == 0) {
        /* clavier */
        deplacer_joueur(&joueur);
        gerer_saut(&joueur);
        gerer_tir(&joueur, tirs);

        /* logique */
        bouger_bulles(bulles);
        bouger_tirs(tirs);
        bouger_particules(particules);
        bouger_popups(popups);
        gerer_collisions(tirs, bulles, particules, popups, score, &combo, &tick_combo);

        /* gestion du combo : il s'arrete si on attend trop */
        if (tick_combo > 0) {
            tick_combo = tick_combo - 1;
        } else {
            combo = 0;
        }

        /* on regarde si le joueur est touche */
        for (i = 0; i < MAX_BULLES; i++) {
            if (bulles[i].active == 1) {
                if (collision_bulle_joueur(&bulles[i], &joueur) == 1) {
                    perdu = 1;
                    declencher_shake(10);
                    exploser_particules(particules, joueur.x + joueur.tx / 2,
                                        joueur.y + joueur.ty / 2, 255, 80, 80);
                }
            }
        }

        /* toutes les bulles mortes ? */
        if (compter_bulles(bulles) == 0) {
            gagne = 1;
        }

        /* gestion du temps */
        compteur_temps = compteur_temps + 1;
        if (compteur_temps >= 60) {
            temps = temps - 1;
            compteur_temps = 0;
        }
        if (temps <= 0) {
            perdu = 1;
        }

        /* affichage */
        afficher_fond(niveau, etoiles);
        afficher_bulles(bulles);
        afficher_tirs(tirs);
        afficher_particules(particules);
        afficher_joueur(&joueur);
        afficher_popups(popups);
        afficher_hud(pseudo, *score, temps, niveau, combo);
        afficher_ecran();

        rest(16);
    }

    /* bonus de temps si gagne */
    if (gagne == 1) {
        bonus_temps = temps * 50;
        *score = *score + bonus_temps;

        /* petite animation de bonus */
        for (i = 0; i < 30; i++) {
            afficher_fond(niveau, etoiles);
            afficher_particules(particules);
            afficher_joueur(&joueur);
            afficher_hud(pseudo, *score, temps, niveau, 1);
            {
                char texte[100];
                sprintf(texte, "BONUS DE TEMPS : +%d  (gagne en %ds)",
                        bonus_temps, 60 - temps);
                textout_centre_ex(page, font, texte,
                                  LARGEUR / 2 + 2, HAUTEUR / 2 + 2,
                                  makecol(0, 0, 0), -1);
                textout_centre_ex(page, font, texte, LARGEUR / 2, HAUTEUR / 2,
                                  makecol(255, 220, 50), -1);
            }
            bouger_particules(particules);
            afficher_ecran();
            rest(50);
        }
    }

    if (key[KEY_ESC]) echap = 1;

    /* on libere */
    detruire_bulles(bulles);
    detruire_tirs(tirs);
    detruire_particules(particules);
    detruire_popups(popups);
    detruire_etoiles(etoiles);

    if (echap == 1) return -1;
    if (gagne == 1) return 1;
    return 0;
}

/* La boucle du niveau du Boss */
int jouer_boss(char* pseudo, int* score)
{
    Joueur joueur;
    Bulle* bulles;
    Projectile* tirs;
    Particule* particules;
    PopupScore* popups;
    Etoile* etoiles;
    Boss* boss;
    int temps;
    int compteur_temps;
    int gagne;
    int perdu;
    int echap;
    int i, j;
    int combo;
    int tick_combo;
    int bonus_temps;

    /* init */
    init_joueur(&joueur);
    bulles = creer_bulles();
    tirs = creer_tirs();
    particules = creer_particules();
    popups = creer_popups();
    etoiles = creer_etoiles();
    boss = creer_boss();
    init_boss(boss);

    temps = 90;
    compteur_temps = 0;
    gagne = 0;
    perdu = 0;
    echap = 0;
    combo = 0;
    tick_combo = 0;

    /* petit decompte */
    for (i = 3; i > 0; i--) {
        afficher_fond(4, etoiles);
        afficher_hud(pseudo, *score, temps, 4, 1);
        afficher_joueur(&joueur);
        afficher_boss(boss);
        afficher_barre_boss(boss);
        afficher_decompte(i);
        afficher_ecran();
        rest(700);
    }

    /* boucle du boss */
    while (!key[KEY_ESC] && gagne == 0 && perdu == 0) {
        /* clavier */
        deplacer_joueur(&joueur);
        gerer_saut(&joueur);
        gerer_tir(&joueur, tirs);

        /* logique */
        bouger_boss(boss, bulles);
        bouger_bulles(bulles);
        bouger_tirs(tirs);
        bouger_particules(particules);
        bouger_popups(popups);
        gerer_collisions(tirs, bulles, particules, popups, score, &combo, &tick_combo);

        /* combo timeout */
        if (tick_combo > 0) {
            tick_combo = tick_combo - 1;
        } else {
            combo = 0;
        }

        /* tirs sur le boss */
        for (i = 0; i < MAX_TIRS; i++) {
            if (tirs[i].active == 1) {
                if (collision_tir_boss(&tirs[i], boss) == 1) {
                    tirs[i].active = 0;
                    boss->vie = boss->vie - 1;
                    boss->touche = 10;
                    *score = *score + 200;
                    ajouter_popup(popups, (int)boss->x + boss->tx / 2,
                                  (int)boss->y, 200);
                    exploser_particules(particules, (int)boss->x + boss->tx / 2,
                                        (int)boss->y + boss->ty / 2, 255, 100, 200);
                    declencher_shake(5);
                    if (boss->vie <= 0) {
                        boss->active = 0;
                        gagne = 1;
                        *score = *score + 2000;
                        /* gros bouquet de particules */
                        for (j = 0; j < 5; j++) {
                            exploser_particules(particules,
                                (int)boss->x + (rand() % boss->tx),
                                (int)boss->y + (rand() % boss->ty),
                                200 + rand() % 56, 100 + rand() % 100, 50);
                        }
                        declencher_shake(20);
                    }
                }
            }
        }

        /* boss touche le joueur */
        if (collision_boss_joueur(boss, &joueur) == 1) {
            perdu = 1;
            declencher_shake(15);
            exploser_particules(particules, joueur.x + joueur.tx / 2,
                                joueur.y + joueur.ty / 2, 255, 80, 80);
        }

        /* bulles touchent le joueur */
        for (i = 0; i < MAX_BULLES; i++) {
            if (bulles[i].active == 1) {
                if (collision_bulle_joueur(&bulles[i], &joueur) == 1) {
                    perdu = 1;
                    declencher_shake(15);
                    exploser_particules(particules, joueur.x + joueur.tx / 2,
                                        joueur.y + joueur.ty / 2, 255, 80, 80);
                }
            }
        }

        /* gestion du temps */
        compteur_temps = compteur_temps + 1;
        if (compteur_temps >= 60) {
            temps = temps - 1;
            compteur_temps = 0;
        }
        if (temps <= 0) {
            perdu = 1;
        }

        /* affichage */
        afficher_fond(4, etoiles);
        afficher_bulles(bulles);
        afficher_tirs(tirs);
        afficher_boss(boss);
        afficher_particules(particules);
        afficher_joueur(&joueur);
        afficher_popups(popups);
        afficher_hud(pseudo, *score, temps, 4, combo);
        afficher_barre_boss(boss);
        afficher_ecran();

        rest(16);
    }

    /* bonus de temps si gagne */
    if (gagne == 1) {
        bonus_temps = temps * 100;
        *score = *score + bonus_temps;
        for (i = 0; i < 40; i++) {
            afficher_fond(4, etoiles);
            afficher_particules(particules);
            afficher_joueur(&joueur);
            afficher_hud(pseudo, *score, temps, 4, 1);
            {
                char texte[100];
                sprintf(texte, "BOSS VAINCU !  +2000   BONUS TEMPS : +%d", bonus_temps);
                textout_centre_ex(page, font, texte,
                                  LARGEUR / 2 + 2, HAUTEUR / 2 + 2,
                                  makecol(0, 0, 0), -1);
                textout_centre_ex(page, font, texte, LARGEUR / 2, HAUTEUR / 2,
                                  makecol(255, 220, 50), -1);
            }
            bouger_particules(particules);
            /* explosion en continu */
            if (i % 3 == 0) {
                exploser_particules(particules,
                    rand() % LARGEUR,
                    100 + rand() % 300,
                    255, 200 + rand() % 56, 50);
            }
            afficher_ecran();
            rest(60);
        }
    }

    if (key[KEY_ESC]) echap = 1;

    detruire_bulles(bulles);
    detruire_tirs(tirs);
    detruire_particules(particules);
    detruire_popups(popups);
    detruire_etoiles(etoiles);
    detruire_boss(boss);

    if (echap == 1) return -1;
    if (gagne == 1) return 1;
    return 0;
}

/* La boucle d'une partie complete */
int jouer_partie(char* pseudo, int niveau_depart)
{
    int niveau;
    int score;
    int res;

    niveau = niveau_depart;
    score = 0;

    /* niveaux 1 a 3 */
    while (niveau <= 3) {
        res = jouer_niveau(pseudo, niveau, &score);
        if (res == -1) return score;
        if (res == 0) {
            afficher_defaite(score);
            if (niveau > 1) sauvegarder(pseudo, niveau - 1);
            ajouter_score(pseudo, score);
            return score;
        }
        /* gagne : on sauvegarde et on passe au suivant */
        sauvegarder(pseudo, niveau);
        niveau = niveau + 1;
    }

    /* niveau du boss */
    res = jouer_boss(pseudo, &score);
    if (res == -1) {
        ajouter_score(pseudo, score);
        return score;
    }
    if (res == 0) {
        afficher_defaite(score);
        sauvegarder(pseudo, 3);
        ajouter_score(pseudo, score);
        return score;
    }

    /* victoire totale */
    sauvegarder(pseudo, 4);
    afficher_victoire(score);
    ajouter_score(pseudo, score);
    return score;
}