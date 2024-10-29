#include<stdlib.h>
#include<graph.h>


void affiche_boutons_result(void) {

     couleur c;
    InitialiserGraphique();
    CreerFenetre(100,100,500,500);
    c = CouleurParNom("white");
	EffacerEcran(c);
    /*rectangle du J1*/
    DessinerRectangle(70,165,150,50);
    /*rectangle du J1*/
    DessinerRectangle(265,165,150,50); 
    c=CouleurParNom("dark red");
    ChoisirCouleurDessin(c);
    EcrireTexte(100,200,"Joueur 1",2);
    c=CouleurParNom("dark blue");
    ChoisirCouleurDessin(c);
    EcrireTexte(300,200,"Joueur 2",2);

}



int main()
{
    affiche_boutons_result();
    Touche();
    FermerGraphique();
    return EXIT_SUCCESS;
}