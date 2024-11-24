# include <stdio.h>
# include <stdlib.h>
# include <graph.h>
# include "menu_de_fin_v3.h"

void dessine_grille(int taille_grille) {
	/* Trace une grille de 400x400 pixels de taille taille_grille dans la fenêtre */
	int i;
	int j;
	int cote_par_carre = (400/taille_grille);
	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			ChoisirCouleurDessin(CouleurParNom("black"));
			DessinerRectangle(50 + (cote_par_carre*i), 50 + (cote_par_carre*j), cote_par_carre, cote_par_carre);
		}
	}
}

int compte_nb_cases_occupees(int grille[9][9], int taille_grille) {
	/* Renvoie le nombre de cases occupées (non vides) */
	int compteur = 0;
	int i,j;
	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			if (grille[i][j] != 0) {
				compteur++;
			}
		}
	}
	return compteur;
}

void initialise_grille(int grille[9][9], int taille_grille) {
	/* Initialise toutes les valeurs de la grille à 0 */
	int i;
	int j;

	for(i = 0; i != taille_grille; i++) {
		for(j = 0; j != taille_grille; j++) {
			grille[i][j] = 0;
		}
	}
}

char* initialiser_sprites(int taille_grille, int sprite_voulu) {
	/* Renvoie les sprites correspondant à la bonne taille de la 
	grille. Le chargement des sprites ne se fait pas dans cette fonction */
	char* sprites[4]; 
	int i;

	switch (taille_grille) { 
		case 3:
			chdir("3_3");
			break;
		case 4:
			chdir("4_4");
			break;
		case 5:
			chdir("5_5");
			break;
		case 6:
			chdir("6_6");
			break;
		case 7:
			chdir("7_7");
			break;
		case 8:
			chdir("8_8");
			break;
		case 9:
			chdir("9_9");
			break;
	}

	sprites[0] = "j1.png";
	sprites[1] = "j2.png";
	sprites[2] = "croix_j1.png";
	sprites[3] = "croix_j2.png";

	return sprites[sprite_voulu];
} 

int choisir_emplacement_pion(int joueur, int grille[9][9], int taille_grille) {
	/* J1 : Rouge J2 : Bleu */
	/* Renvoie 1 si le joueur a cliqué sur une case ou non */
	int i,j;
	int cote_par_carre = (400/taille_grille);
	char* sprite;
	int sprite_charge;
	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			if (souris_clique_bouton(50 + (cote_par_carre*i), 50 + (cote_par_carre*j), cote_par_carre, cote_par_carre) && grille[i][j] == 0) {
				if (joueur == 1) {
					sprite = initialiser_sprites(taille_grille, 0);
				}
				else {
					sprite = initialiser_sprites(taille_grille, 1);
				}
				sprite_charge = ChargerSprite(sprite);
				if (sprite_charge == -1) {
					printf("Erreur de chargement de sprite.\n");
					return EXIT_FAILURE;
				}
				AfficherSprite(sprite_charge, 50 + (cote_par_carre*i), 50 + (cote_par_carre*j));
				LibererSprite(sprite_charge);
				chdir("..");
				dessine_grille(taille_grille);
				grille[i][j] = joueur;
				return 1;
			}
		}
	}
	return 0;
}

int choisir_emplacement_croix(int joueur, int grille[9][9], int taille_grille) {
	/* J1 : Rouge J2 : Bleu */
	/* Renvoie 1 si le joueur a cliqué sur une case ou non */
	int i,j;
	int cote_par_carre = (400/taille_grille);
	char* sprite;
	int sprite_charge;
	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			if (souris_clique_bouton(50 + (cote_par_carre*i), 50 + (cote_par_carre*j), cote_par_carre, cote_par_carre) && grille[i][j] == 0) {
				/* ChoisirCouleurDessin(c);
				RemplirRectangle(50 + (cote_par_carre*i), 50 + (cote_par_carre*j), cote_par_carre, cote_par_carre);
				dessine_grille(taille_grille); */
				if (joueur ==  1) {
					sprite = initialiser_sprites(taille_grille, 2);
				}
				else {
					sprite = initialiser_sprites(taille_grille, 3);
				}
				sprite_charge = ChargerSprite(sprite);
				if (sprite_charge == -1) {
					printf("Erreur de chargement de sprite.\n");
					return EXIT_FAILURE;
				}
				AfficherSprite(sprite_charge, 50 + (cote_par_carre*i), 50 + (cote_par_carre*j));
				LibererSprite(sprite_charge);
				dessine_grille(taille_grille);
				grille[i][j] = 3;
				return 1;
			}
		}
	}
	return 0;
}

int deplacement_valide(int joueur, int pos_deplacement_x, int pos_deplacement_y, int grille[9][9], int taille_grille) {
	/* Renvoie 1 si le déplacement est valide, 0 sinon. */
	int i,j;
	int pos_joueur_x, pos_joueur_y;

	/* Récupère les coordonnées de la position actuelle du joueur */
	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			if (grille[i][j] == joueur) {
				pos_joueur_x = i;
				pos_joueur_y = j;
			}
		}
	}

	/* Cas des 6 cases au dessus et en dessous du joueur */
	for (i = (pos_joueur_x-1); i != (pos_joueur_x+2); i++) {
		if (pos_deplacement_x == i 
			&& (pos_deplacement_y == pos_joueur_y-1 || pos_deplacement_y == pos_joueur_y+1)
		 	&& grille[pos_deplacement_x][pos_deplacement_y] == 0) {
			return 1;
		}
	}
	/* Cas des 2 cases à gauche et à droite du joueur */
	if ((pos_deplacement_x == pos_joueur_x-1 || pos_deplacement_x == pos_joueur_x+1)
		&& pos_deplacement_y == pos_joueur_y
		&& grille[pos_deplacement_x][pos_deplacement_y] == 0) {
		return 1;
	}
	return 0;

}

int deplacer_pion(int joueur, int grille[9][9], int taille_grille) {
	/* Renvoie 1 si le déplacement s'est bien effectué, 0 sinon */
	int i,j;
	int cote_par_carre = (400/taille_grille);
	int pos_deplacement_x, pos_deplacement_y;
	int pos_joueur_x, pos_joueur_y;
	char* sprite;
	int sprite_charge;

	/* Récupère les coordonnées du déplacement souhaité en fonction de l'endroit cliqué par l'utilisateur */
	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			if (souris_clique_bouton(50 + (cote_par_carre*i), 50 + (cote_par_carre*j), cote_par_carre, cote_par_carre)) {
				pos_deplacement_x = i;
				pos_deplacement_y = j;
			}
		}
	}

	/* Récupère les coordonnées actuelles du joueur */
	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			if (grille[i][j] == joueur) {
				pos_joueur_x = i;
				pos_joueur_y = j;
			}
		}
	}

	if (deplacement_valide(joueur, pos_deplacement_x, pos_deplacement_y, grille, taille_grille)) {
		int cote_par_carre = 400/taille_grille;
		grille[pos_deplacement_x][pos_deplacement_y] = joueur;
		grille[pos_joueur_x][pos_joueur_y] = 0;
		if (joueur == 1) {
			sprite = initialiser_sprites(taille_grille, 0);
		}
		else {
			sprite = initialiser_sprites(taille_grille, 1);
		} 
		sprite_charge = ChargerSprite(sprite);
		AfficherSprite(sprite_charge, 51 + (pos_deplacement_x*cote_par_carre), 50 + (pos_deplacement_y*cote_par_carre));
		LibererSprite(sprite_charge);
		ChoisirCouleurDessin(CouleurParNom("white"));
		RemplirRectangle(50 + (cote_par_carre*pos_joueur_x), 50 + (cote_par_carre*pos_joueur_y), cote_par_carre, cote_par_carre);
		dessine_grille(taille_grille);
		return 1;
	}
	return 0;
}

int deplacement_possible(int joueur, int grille[9][9], int taille_grille) {
	/* Renvoie 1 si un déplacement est possible, 0 sinon */
	int i,j;
	int pos_joueur_x, pos_joueur_y;

	/* Récupère les coordonnées actuelle du joueur */
	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			if (grille[i][j] == joueur) {
				pos_joueur_x = i;
				pos_joueur_y = j;
			}
		}
	}

	/* Vérifie si au moins une des 8 cases adjacentes à celles du joueur est libre */
	for (i = (pos_joueur_x-1); i != (pos_joueur_x+2); i++) {
		for (j = (pos_joueur_y-1); j != (pos_joueur_y+2); j++) {
			if (grille[i][j] == 0 && i < taille_grille && j < taille_grille && i >= 0 && j >= 0) {
				return 1;
			}
		}
	}
	return 0;
}

int choisir_emplacement_pion_ordi(int grille[9][9], int taille_grille) {
	/* Choisit aléatoirement un emplacement non occupé où placer le pion de l'ordinateur */
	int pion_x, pion_y;
	char* sprite;
	int sprite_charge;
	int cote_par_carre = 400/taille_grille;
	srand(time(NULL));

	do {
		pion_x = (rand() % taille_grille);
		pion_y = (rand() % taille_grille); 
	} while (grille[pion_x][pion_y] == 1);

	grille[pion_x][pion_y] = 2;
	sprite = initialiser_sprites(taille_grille, 1);
	sprite_charge = ChargerSprite(sprite);
	if (sprite_charge == -1) {
		printf("Erreur de chargement de sprite.\n");
		return EXIT_FAILURE;
	}
	AfficherSprite(sprite_charge, 50 + (pion_x*cote_par_carre), 50 + (pion_y*cote_par_carre));
	LibererSprite(sprite_charge);
	dessine_grille(taille_grille);
	return EXIT_SUCCESS;
}

void temmps_d_attente_ordi(void) {
	/* Permet d'attendre 0.5 seconde entre chaque action de l'ordinateur */
	unsigned long attente = Microsecondes() + 500000L;
	while (Microsecondes() < attente) {
		/* Attente */
	}
}

void deplacer_pion_ordi(int grille[9][9], int taille_grille) {
	/* Choisit aléatoirement une position non occupée de la grille
	dans laquelle déplacer le pion (choisit aléatoirement jusqu'à
	prendre une case adjacente) */
	couleur c;
	char* sprite;
	int sprite_charge;
	int pos_ordi_x, pos_ordi_y;
	int deplacement_x, deplacement_y;
	int i, j;
	int cote_par_carre = 400/taille_grille;

	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			if (grille[i][j] == 2) {
				pos_ordi_x = i;
				pos_ordi_y = j;
			}
		}
	}

	do {
		deplacement_x = (rand() % taille_grille);
		deplacement_y = (rand() % taille_grille);
	} while (!deplacement_valide(2, deplacement_x, deplacement_y, grille, taille_grille));

	grille[deplacement_x][deplacement_y] = 2;
	grille[pos_ordi_x][pos_ordi_y] = 0;
	sprite = initialiser_sprites(taille_grille, 1);
	sprite_charge = ChargerSprite(sprite);
	AfficherSprite(sprite_charge, 51 + (deplacement_x*cote_par_carre), 50 + (deplacement_y*cote_par_carre));
	LibererSprite(sprite_charge);
	ChoisirCouleurDessin(c);
	ChoisirCouleurDessin(CouleurParNom("white"));
	RemplirRectangle(50 + (cote_par_carre*pos_ordi_x), 50 + (cote_par_carre*pos_ordi_y), cote_par_carre, cote_par_carre);
	dessine_grille(taille_grille);
}

void placer_croix_ordi(int grille[9][9], int taille_grille) {
	/* Choisit aléatoirement une case non occupée de la grille pour y placer une croix */
	int pos_croix_x, pos_croix_y;
	int cote_par_carre = (400/taille_grille);
	char* sprite;
	int sprite_charge;

	do {
		pos_croix_x = rand() % taille_grille;
		pos_croix_y = rand() % taille_grille;
	} while (grille[pos_croix_x][pos_croix_y] != 0);
	grille[pos_croix_x][pos_croix_y] = 3;
	sprite = initialiser_sprites(taille_grille, 3);
	sprite_charge = ChargerSprite(sprite);
	if (sprite_charge == -1) {
		printf("Erreur de chargement de sprite.\n");
		return;
	}
	AfficherSprite(sprite_charge, 50 + (cote_par_carre*pos_croix_x), 50 + (cote_par_carre*pos_croix_y));
	LibererSprite(sprite_charge);
	dessine_grille(taille_grille);
}

int partie_a_deux_joueurs(int taille_grille) {
	/* FONCTION PRINCIPALE : Boucle du déroulement d'une partie à deux joueurs */
	int joueur = 1;
	int grille[9][9];
	unsigned long cycle = 20000L;
	unsigned long suivant = Microsecondes() + cycle;
	int deplacement_fini = 0;
	InitialiserGraphique();
	CreerFenetre(100,100,500,500);
	initialise_grille(grille, taille_grille);
	dessine_grille(taille_grille);

	/* Phase de placement des pions */
	while (compte_nb_cases_occupees(grille, taille_grille) < 2) {
		if (Microsecondes() > suivant) {
			suivant = Microsecondes() + cycle;

			/* Texte en bas de grille */
			if (joueur == 1) {

				ChoisirCouleurDessin(CouleurParNom("dark red"));
				EcrireTexte(250-(TailleChaineEcran("Tour du Joueur 1",1)/2), 475, "Tour du Joueur 1", 1);
			}
			/* Texte en bas de grille */
			else {
				ChoisirCouleurDessin(CouleurParNom("white"));
				RemplirRectangle(0,460,500,25);
				ChoisirCouleurDessin(CouleurParNom("dark blue"));
				EcrireTexte(250-(TailleChaineEcran("Tour du Joueur 2",1)/2), 475, "Tour du Joueur 2", 1);

				
			}
			if (SourisCliquee()) {
				int nb_cases = compte_nb_cases_occupees(grille, taille_grille);
				choisir_emplacement_pion(joueur, grille, taille_grille);
				/* Permet d'éviter de passer au joueur suivant si on clique sur une case non vide */
				if (nb_cases != compte_nb_cases_occupees(grille, taille_grille)) {
					if (joueur == 1) {
						joueur = 2;
					}
					else {
						joueur = 1;
					}
				}
				/* Permet d'effacer le texte "Tour du joueur x" en bas de la page */
				ChoisirCouleurDessin(CouleurParNom("white"));
				RemplirRectangle(0,460,500,25);
			}
		}
	}
	

	/* Alterne les tours jusqu'à ce que la grille soit remplie */
	while ((compte_nb_cases_occupees(grille, taille_grille) < (taille_grille*taille_grille))) {
		if (Microsecondes() > suivant) {
			suivant = Microsecondes() + cycle;
			/* Texte en bas de grille */
			if (joueur == 1) {

				ChoisirCouleurDessin(CouleurParNom("dark red"));
				EcrireTexte(250-(TailleChaineEcran("Tour du Joueur 1",1)/2), 475, "Tour du Joueur 1", 1);
			}
			/* Texte en bas de grille */
			else {
				ChoisirCouleurDessin(CouleurParNom("white"));
				RemplirRectangle(0,460,500,25);
				ChoisirCouleurDessin(CouleurParNom("dark blue"));
				EcrireTexte(250-(TailleChaineEcran("Tour du Joueur 2",1)/2), 475, "Tour du Joueur 2", 1);
			}
			if (!deplacement_possible(joueur, grille, taille_grille)) {
				FermerGraphique();
				if (joueur == 1) {
					joueur = 2;
				}
				else {
					joueur = 1;
				}
				resultat(joueur);
				return EXIT_SUCCESS;
			}
			if (SourisCliquee()) {
				int nb_cases = compte_nb_cases_occupees(grille, taille_grille);
				if (!deplacement_fini) {
					deplacement_fini = deplacer_pion(joueur, grille, taille_grille);
				}
				else {
					choisir_emplacement_croix(joueur, grille, taille_grille);
					/* Permet d'éviter de passer au joueur suivant si on clique sur une case non vide */
					if (nb_cases != compte_nb_cases_occupees(grille, taille_grille)) {
						if (joueur == 1) {
							joueur = 2;
						}
						else {
							joueur = 1;
						}
						deplacement_fini = 0;
					}
				}
				ChoisirCouleurDessin(CouleurParNom("white"));
				RemplirRectangle(0,460,500,25);
			}
		}
	}
	FermerGraphique();
	resultat(joueur);
	return EXIT_SUCCESS;
}


int partie_a_un_joueur(int taille_grille) {
	/* FONCTION PRINCIPALE : Boucle du déroulement d'une partie à un joueur (contre l'ordinateur) */
	int joueur = 1;
	int grille[9][9];
	unsigned long cycle = 20000L;
	unsigned long suivant = Microsecondes() + cycle;
	int deplacement_fini = 0;
	InitialiserGraphique();
	CreerFenetre(100,100,500,500);
	initialise_grille(grille, taille_grille);
	dessine_grille(taille_grille);

	/* Phase de placement des pions */
	while (compte_nb_cases_occupees(grille, taille_grille) < 2) {
		if (Microsecondes() > suivant) {
			suivant = Microsecondes() + cycle;
			/* Texte en bas de grille */
			if (joueur == 1) {

				ChoisirCouleurDessin(CouleurParNom("dark red"));
				EcrireTexte(250-(TailleChaineEcran("Tour du Joueur 1",1)/2), 475, "Tour du Joueur 1", 1);
			}
			/* Texte en bas de grille */
			else {
				ChoisirCouleurDessin(CouleurParNom("white"));
				RemplirRectangle(0,460,500,25);
				ChoisirCouleurDessin(CouleurParNom("dark blue"));
				EcrireTexte(250-(TailleChaineEcran("Tour du Joueur 2",1)/2), 475, "Tour du Joueur 2", 1);
			}
			if (SourisCliquee() && joueur == 1) {
				choisir_emplacement_pion(joueur, grille, taille_grille);
				joueur = 2;
				/* Permet d'effacer le texte "Tour du joueur x" en bas de la page */
				ChoisirCouleurDessin(CouleurParNom("white"));
				RemplirRectangle(0,460,500,25);
			}
			else if (joueur == 2) {
				temmps_d_attente_ordi();
				choisir_emplacement_pion_ordi(grille, taille_grille);
				temmps_d_attente_ordi();
				joueur = 1;
				/* Permet d'effacer le texte "Tour du joueur x" en bas de la page */
				ChoisirCouleurDessin(CouleurParNom("white"));
				RemplirRectangle(0,460,500,25);
			}
		}
	}
	

	/* Alterne les tours jusqu'à ce que la grille soit remplie */
	while ((compte_nb_cases_occupees(grille, taille_grille) < (taille_grille*taille_grille))) {
		if (Microsecondes() > suivant) {
			suivant = Microsecondes() + cycle;
			/* Texte en bas de grille */
			if (joueur == 1) {

				ChoisirCouleurDessin(CouleurParNom("dark red"));
				EcrireTexte(250-(TailleChaineEcran("Tour du Joueur 1",1)/2), 475, "Tour du Joueur 1", 1);
			}
			/* Texte en bas de grille */
			else {
				ChoisirCouleurDessin(CouleurParNom("white"));
				RemplirRectangle(0,460,500,25);
				ChoisirCouleurDessin(CouleurParNom("dark blue"));
				EcrireTexte(250-(TailleChaineEcran("Tour du Joueur 2",1)/2), 475, "Tour du Joueur 2", 1);
			}
			if (!deplacement_possible(joueur, grille, taille_grille)) {
				FermerGraphique();
				if (joueur == 1) {
					joueur = 2;
				}
				else {
					joueur = 1;
				}
				resultat(joueur);
				return EXIT_SUCCESS;
			}
			if (SourisCliquee() && joueur == 1) {
				int nb_cases = compte_nb_cases_occupees(grille, taille_grille);
				if (!deplacement_fini) {
					deplacement_fini = deplacer_pion(joueur, grille, taille_grille);
				}
				else {
					choisir_emplacement_croix(joueur, grille, taille_grille);
					/* Permet d'éviter de passer au joueur suivant si on clique sur une case non vide */
					if (nb_cases != compte_nb_cases_occupees(grille, taille_grille)) {
						joueur = 2;
						deplacement_fini = 0;
					}
				}
				ChoisirCouleurDessin(CouleurParNom("white"));
				RemplirRectangle(0,460,500,25);
			}
			else if (joueur == 2) {
				if (deplacement_possible(joueur, grille, taille_grille)) {
					temmps_d_attente_ordi();
					deplacer_pion_ordi(grille, taille_grille);
					temmps_d_attente_ordi();
					placer_croix_ordi(grille, taille_grille);
					temmps_d_attente_ordi();
					joueur = 1;
					ChoisirCouleurDessin(CouleurParNom("white"));
					RemplirRectangle(0,460,500,25);
				}
				else {
					FermerGraphique();
					joueur = 1;
					resultat(joueur);
					return EXIT_SUCCESS;
				}
			}
		}
	}
	FermerGraphique();
	resultat(joueur);
	return EXIT_SUCCESS;
}