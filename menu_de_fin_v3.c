#include<stdlib.h>
#include<graph.h>

void affiche_boutons_result_joueur_un_win(void) {

    couleur c;
    c = CouleurParNom("white");
	EffacerEcran(c);
	c=CouleurParNom("dark red");
    ChoisirCouleurDessin(c);
	RemplirRectangle(120,120,55,150);
	c=CouleurParNom("dark blue");
    ChoisirCouleurDessin(c);
	RemplirRectangle(320,170,55,100);  
    /*rectangle du Rejouer*/ 
    DessinerRectangle(170,300,170,50);
    /*rectangle du quitter*/
	DessinerRectangle(170,375,170,50);
    c=CouleurParNom("dark red");
    ChoisirCouleurDessin(c);
    EcrireTexte(100,50,"GAGNER",2);
    EcrireTexte(100,95,"Joueur 1",2);
    c=CouleurParNom("dark blue");
    ChoisirCouleurDessin(c);
    EcrireTexte(300,50,"PERDU",2);
    EcrireTexte(300,145,"Joueur 2",2);
	 c=CouleurParNom("black");
    ChoisirCouleurDessin(c);
	EcrireTexte(230,220,"VS",2);
	c = CouleurParNom("green");
	ChoisirCouleurDessin(c);
	EcrireTexte(190,412, "QUITTER", 2);
	c = CouleurParNom("blue");
	ChoisirCouleurDessin(c);
	EcrireTexte(200,335, "Rejouer", 2);

}

void affiche_boutons_result_joueur_deux_win(void) {

     couleur c;
    c = CouleurParNom("white");
	EffacerEcran(c);
	c=CouleurParNom("dark blue");
    ChoisirCouleurDessin(c);
	RemplirRectangle(320,110,55,150);
	c=CouleurParNom("dark red");
    ChoisirCouleurDessin(c);
	RemplirRectangle(120,160,55,100);  
    /*rectangle du Rejouer*/ 
    DessinerRectangle(170,300,170,50);
    /*rectangle du quitter*/
	DessinerRectangle(170,375,170,50);
    c=CouleurParNom("dark red");
    ChoisirCouleurDessin(c);
    EcrireTexte(100,50,"PERDU",2);
    EcrireTexte(100,145,"Joueur 1",2);
    c=CouleurParNom("dark blue");
    ChoisirCouleurDessin(c);
    EcrireTexte(300,50,"GAGNER",2);
    EcrireTexte(300,95,"Joueur 2",2);
	c=CouleurParNom("black");
    ChoisirCouleurDessin(c);
	EcrireTexte(230,220,"VS",2);
	c = CouleurParNom("green");
	ChoisirCouleurDessin(c);
	EcrireTexte(190,412, "QUITTER", 2);
	c = CouleurParNom("blue");
	ChoisirCouleurDessin(c);
	EcrireTexte(200,335, "REJOUER", 2);

}


int souris_clique_bouton(int bouton_x, int bouton_y, int largeur, int hauteur) {
	/* Prend en argument les coordonnées x et y du point en haut
	à gauche du bouton, sa largeur et sa hauteur puis renvoie un booléen si 
	la souris clique dans la zone du bouton (0 si oui, 1 sinon) */
	int hitbox_largeur[500];
	int hitbox_hauteur[500];
	int i;
	int j;
	SourisCliquee();

	/* Remplit le tableau hitbox_largeur avec toutes les coordonnées x qui correspondent
	à celles du bouton */
	for (i = 0; i != largeur; i++) {
		hitbox_largeur[i] = i + bouton_x;
	}

	/* Remplit le tableau hitbox_hauteur avec toutes les coordonnées y qui correspondent
	à celles du bouton */
	for (i = 0; i != hauteur; i++) {
		hitbox_hauteur[i] = i + bouton_y;
	}

	/* Vérifie si les coordonnées de la souris sont présentes dans les tableaux
	qui définissent la hitbox du bouton */
	for (i = 0; i != largeur; i++) {
		for (j = 0; j != hauteur; j++) {
			if ((hitbox_largeur[i] == _X) && (hitbox_hauteur[j] == _Y)) {
				return 1;
			}
		}
	}
	return 0;
}



int main(void)
{
	InitialiserGraphique();
	CreerFenetre(100,100,500,500);
	affiche_boutons_result_joueur_deux_win();
	while (1) {
		if (souris_clique_bouton(150,375,150,50)) { 
			FermerGraphique();
			return EXIT_SUCCESS;
		}
		if (souris_clique_bouton(170,300,170,50)) {
			couleur c;
			c=CouleurParNom("white");
			EffacerEcran(c);
			affiche_boutons_result_joueur_un_win();
			 while (1) {
				if (souris_clique_bouton(150,375,150,50)) { 
					FermerGraphique();
					return EXIT_SUCCESS;
				}
			}
		}
	} 

    return EXIT_SUCCESS;
}