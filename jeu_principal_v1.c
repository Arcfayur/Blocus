# include <stdio.h>
# include <stdlib.h>
# include <graph.h>

void dessine_grille(int taille_grille) {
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


void initialise_grille(int taille_grille) {
	int grille[9][9]; 
	int i;
	int j;

	for(i = 0; i != taille_grille; i++) {
		for(j = 0; j != taille_grille; j++) {
			grille[i][j] = 0;
		}
	}
}

int choisir_emplacement_pion(int joueur, int taille_grille) {
	/* J1 : Bleu J2 : Rouge */
	/* Renvoie 1 si le joueur a cliqué sur une case ou non */
	couleur c;
	int i,j;
	int cote_par_carre = (400/taille_grille);
	if (joueur == 1) {
		c = CouleurParNom("dark blue");
	}
	else {
		c = CouleurParNom("dark red");
	}
	ChoisirCouleurDessin(c);
	for (i = 0; i != taille_grille; i++) {
		for (j = 0; j != taille_grille; j++) {
			if (souris_clique_bouton(50 + (cote_par_carre*i), 50 + (cote_par_carre*j), cote_par_carre, cote_par_carre)) {
				DessinerArc(50 + (cote_par_carre*i), 50 + (cote_par_carre*j), cote_par_carre, cote_par_carre,360,360);
				RemplirArc(50 + (cote_par_carre*i), 50 + (cote_par_carre*j), cote_par_carre, cote_par_carre,360,360);
			}
		}
	}

}


int partie_a_deux_joueurs(int taille_grille) {
	int joueur = 1;
	InitialiserGraphique();
	CreerFenetre(100,100,500,500);
	initialise_grille(taille_grille);
	while (1) {
		dessine_grille(taille_grille);
		choisir_emplacement_pion(joueur, taille_grille);
		
	}
}
