//déclaration des fonctionnalités supplémentaires
#include <stdio.h> //pour printf
#include <stdlib.h> //pour return EXIT_SUCCESS
#include <string.h> //pour strcmp
#include <time.h> //pour rand
#include <ncurses.h> //pour utiliser les inputs
#include "grille.h" //pour mes propres fonctions
#include "pion.h" //pour mes propres fonctions
#include "fonction_jeu.h" //pour mes propres fonctions

//fonction principale
int main(int argv, char **argc)
{
	int n , m ;
	printf("Veuillez saisir la longueur de la grille : ");
	scanf("%d",&n);
	printf("Veuillez saisir la largeur de la grille : ");
	scanf("%d",&m);
	Grille * GRILLE = initialise_grille(n , m);
	printf("PREMIERE AFFICHAGE DE LA GRILLE :\n\n");
	grille_redessiner(GRILLE);
	//partie pour placer le pion
	printf("PLACEMENT DU PION\n\n");
	int a , b;
	printf("Veuillez saisir l'indice de la ligne de votre pion :");
	scanf("%d",&a);
	printf("Veuillez saisir l'indice de la colonne de votre pion :");
	scanf("%d",&b);
	while(a == 0 || b == 0 || a == GRILLE->longueur - 1 || b == GRILLE->largeur - 1)
	{
		printf("IMPOSSIBLE DE PLACER LE PION DANS UN MUR !!!\n");
		printf("Veuillez saisir l'indice de la ligne de votre pion :");
		scanf("%d",&a);
		printf("Veuillez saisir l'indice de la colonne de votre pion :");
		scanf("%d",&b);
	}
	Pion * hello = creer_pion(a , b);
	printf("AFFICHAGE DE LA GRILLE APRES PLACEMENT DU PION:\n\n");
	placer_pion(GRILLE , hello);
	grille_redessiner(GRILLE);
	pion_en_action(GRILLE , atoi(argc[1]));
	desalloue_pion(&hello);
	grille_vider(GRILLE);
	printf("AFFICHAGE DE LA GRILLE  APRES VIDAGE DE LA GRILLE\n\n");
	grille_redessiner(GRILLE);
	desalloue_grille(&GRILLE);
	return EXIT_SUCCESS;
}
