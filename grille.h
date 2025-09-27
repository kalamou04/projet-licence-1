#ifndef GRILLE_H
#define GRILLE_H
#include "pion.h"

//définition du type enum
typedef enum {MUR , PION , PIEGE , RIEN , TRESOR} Element ;

//définition de la structure grille
typedef struct grille_s {
	int longueur ; //pour la longueur de la grille
	int largeur ; //pour la largeur de la grille
	Element **Matrice ; //pour le tableau de la grille
} Grille ;

//déclaration de la fonction initialise_grille
Grille * initialise_grille(int n , int m);

//déclaration de la fonctiondesalloue_grille
void desalloue_grille(Grille **L);

//déclaration de la fonction grille_vider
void grille_vider(Grille *L);

//déclaration de la fonction grille_redessiner
void grille_redessiner( Grille *L);

#endif
