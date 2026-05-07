#ifndef MENU_H
#define MENU_H

/* Affiche le menu et renvoie le choix */
/* 1 = regles, 2 = nouvelle partie, 3 = reprendre, 4 = top scores, 5 = quitter */
int menu_principal(void);

/* Pour saisir le pseudo */
void saisir_pseudo(char* pseudo);

/* Pour afficher les regles */
void afficher_regles(void);

/* Pour afficher le top scores */
void afficher_top_scores(void);

#endif
