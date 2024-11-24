#ifndef JEU_PRINCIPAL_H
#define JEU_PRINCIPAL_H

void dessine_grille(int taille_grille);
/* Trace une grille de 400x400 pixels de taille taille_grille dans la fenêtre */

int compte_nb_cases_occupees(int grille[9][9], int taille_grille);
/* Renvoie le nombre de cases occupées (non vides) */

void initialise_grille(int grille[9][9], int taille_grille);
/* Initialise toutes les valeurs de la grille à 0 */

char* initialiser_sprites(int taille_grille, int sprite_voulu);
/* Renvoie les sprites correspondant à la bonne taille de la 
grille. Le chargement des sprites ne se fait pas dans cette fonction */

int choisir_emplacement_pion(int joueur, int grille[9][9], int taille_grille);
/* Renvoie 1 si le joueur a cliqué sur une case ou non */

int choisir_emplacement_croix(int joueur, int grille[9][9], int taille_grille);
/* Renvoie 1 si le joueur a cliqué sur une case ou non */

int deplacement_valide(int joueur, int pos_deplacement_x, int pos_deplacement_y, int grille[9][9], int taille_grille);
/* Renvoie 1 si le déplacement est valide, 0 sinon. */

int deplacer_pion(int joueur, int grille[9][9], int taille_grille);
/* Renvoie 1 si le déplacement s'est bien effectué, 0 sinon */

int deplacement_possible(int joueur, int grille[9][9], int taille_grille);
/* Renvoie 1 si un déplacement est possible, 0 sinon */

int choisir_emplacement_pion_ordi(int grille[9][9], int taille_grille);
/* Choisit aléatoirement un emplacement non occupé où placer le pion de l'ordinateur */

void temmps_d_attente_ordi(void);
/* Permet d'attendre 0.5 seconde entre chaque action de l'ordinateur */

void deplacer_pion_ordi(int grille[9][9], int taille_grille);
/* Choisit aléatoirement une position non occupée de la grille
dans laquelle déplacer le pion (choisit aléatoirement jusqu'à
prendre une case adjacente) */

void placer_croix_ordi(int grille[9][9], int taille_grille);
/* Choisit aléatoirement une case non occupée de la grille pour y placer une croix */

int partie_a_deux_joueurs(int taille_grille);
/* FONCTION PRINCIPALE : Boucle du déroulement d'une partie à deux joueurs */

int partie_a_un_joueur(int taille_grille);
/* FONCTION PRINCIPALE : Boucle du déroulement d'une partie à un joueur (contre l'ordinateur) */

#endif