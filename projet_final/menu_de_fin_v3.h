#ifndef MENU_DE_FIN_H
#define MENU_DE_FIN_H

void affiche_boutons_result_joueur_un_win(void);
/* Affiche l'entièreté de l'écran de victoire dans le cas d'une victoire du joueur 1 */

void affiche_boutons_result_joueur_deux_win(void);
/* Affiche l'entièreté de l'écran de victoire dans le cas d'une victoire du joueur 2 */

int resultat(int gagnant);
/* Affiche l'écran de victoire correspondant au vainqueur de la partie */
/* Permet de relancer la partie ou de terminer le programme */

#endif