all : grille
grille : grille.o main.o pion.o fonction_jeu.o
	gcc -o grille grille.o pion.o main.o fonction_jeu.o -lncurses
grille.o : grille.c grille.h 
	gcc -c grille.c
pion.o : pion.c pion.h
	gcc -c pion.c 
fonction_jeu.o : fonction_jeu.c fonction_jeu.h grille.c grille.h pion.c pion.h
	gcc -c fonction_jeu.c
main.o : grille.c grille.h pion.c pion.h fonction_jeu.c fonction_jeu.h main.c 
	gcc -c main.c
clean : 
	rm -f *.o grille
