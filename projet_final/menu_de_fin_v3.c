#include<stdlib.h>
#include<stdio.h>
#include<graph.h>
#include "menu_principal_v3.h"




void affiche_boutons_result_joueur_un_win(void) {
	/* Affiche l'entièreté de l'écran de victoire dans le cas d'une victoire du joueur 1 */
	couleur c;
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
	EcrireTexte(90,50,"VICTOIRE",2);
	EcrireTexte(90,95,"Joueur 1",2);
	c=CouleurParNom("dark blue");
	ChoisirCouleurDessin(c);
	EcrireTexte(300,50,"DEFAITE",2);
	EcrireTexte(300,145,"Joueur 2",2);
	c=CouleurParNom("black");
	ChoisirCouleurDessin(c);
	EcrireTexte(230,220,"VS",2);
	c = CouleurParNom("dark green");
	ChoisirCouleurDessin(c);
	EcrireTexte(190,412, "QUITTER", 2);
	c = CouleurParNom("dark blue");
	ChoisirCouleurDessin(c);
	EcrireTexte(186,337, "REJOUER", 2);
	

}

void affiche_boutons_result_joueur_deux_win(void) {
	/* Affiche l'entièreté de l'écran de victoire dans le cas d'une victoire du joueur 2 */
	couleur c;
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
	EcrireTexte(90,50,"DEFAITE",2);
	EcrireTexte(90,145,"Joueur 1",2);
	c=CouleurParNom("dark blue");
	ChoisirCouleurDessin(c);
	EcrireTexte(300,50,"VICTOIRE",2);
	EcrireTexte(300,95,"Joueur 2",2);
	c=CouleurParNom("black");
	ChoisirCouleurDessin(c);
	EcrireTexte(230,220,"VS",2);
	c = CouleurParNom("dark green");
	ChoisirCouleurDessin(c);
	EcrireTexte(190,412, "QUITTER", 2);
	c = CouleurParNom("dark blue");
	ChoisirCouleurDessin(c);
	EcrireTexte(186,337, "REJOUER", 2);


}


int resultat(int gagnant) {
	/* Affiche l'écran de victoire correspondant au vainqueur de la partie */
	/* Permet de relancer la partie ou de terminer le programme */
	InitialiserGraphique();
	CreerFenetre(100,100,500,500);
	ChargerImageFond("fond.png");
	

	if (gagnant==1) {
		
		affiche_boutons_result_joueur_un_win();
	}
	else {
		
		affiche_boutons_result_joueur_deux_win();
	}
    
    while (1) {
    	
    	if (SourisCliquee()) {
			if (souris_clique_bouton(150,375,150,50)) { 
				FermerGraphique();
				return EXIT_SUCCESS;
			}
			if (souris_clique_bouton(170,300,170,50)) {
				FermerGraphique();
				main();
				return EXIT_SUCCESS;
			}
		}
	} 
    return EXIT_SUCCESS;
}