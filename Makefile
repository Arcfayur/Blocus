jeu : menu_principal_v3.o jeu_principal_v3.o menu_de_fin_v3.o
	gcc -ansi -pedantic -o jeu menu_principal_v3.o jeu_principal_v3.o menu_de_fin_v3.o -lgraph

menu_principal_v3.o : menu_principal_v3.c menu_principal_v3.h jeu_principal_v3.h
	gcc -ansi -pedantic -c menu_principal_v3.c 

jeu_principal_v3.o : jeu_principal_v3.c jeu_principal_v3.h menu_de_fin_v3.h
	gcc -ansi -pedantic -c jeu_principal_v3.c -lgraph 

menu_de_fin_v3.o : menu_de_fin_v3.c menu_de_fin_v3.h menu_principal_v3.h
	gcc -ansi -pedantic -c menu_de_fin_v3.c 

clean :
	rm -f menu_principal_v3.o jeu_principal_v3.o menu_de_fin_v3.o

run : jeu 
	./jeu