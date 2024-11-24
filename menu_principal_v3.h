#ifndef MENU_PRINCIPAL_H
#define MENU_PRINCIPAL_H

void affiche_boutons_joueurs(void);
/* Affiche les boutons du sous-menu */

void affiche_boutons(void);
/* Affiche les boutons du menu principal */

int souris_clique_bouton(int bouton_x, int bouton_y, int largeur, int hauteur);
/* Prend en argument les coordonnées x et y du point en haut
à gauche du bouton, sa largeur et sa hauteur puis renvoie un booléen si 
la souris clique dans la zone du bouton (0 si oui, 1 sinon) */

void previsualisation_grille(int taille_grille);
/* Affiche une mini-grille pour permettre à l'utilisateur de visualiser la grille de jeu en 
fonction de la taille qu'il sélectionne */

void affiche_selection_taille_grille(int taille_grille);
/* Affiche les éléments qui permettent de visualiser la taille de la grille sélectionnée */
/* Celle-ci n'est modifiable qu'avec les FLECHES DIRECTIONNELLES <- ET -> */

void affiche_fleches(void);
/* Affiche les flèches à côté de la barre de sélection de grille (purement esthétique, 
ne fonctionne pas avec la souris) */

int main(void);
/* FONCTION PRINCIPALE : Boucle principale du programme */
/* Appelle les fonctions présentes dans jeu_principal_v<X>.c pour lancer une partie */

#endif