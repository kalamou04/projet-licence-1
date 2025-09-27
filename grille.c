//déclaration des fonctionnalités supplémentaires
#include <stdio.h> //pour printf
#include <stdlib.h> //pour return EXIT_SUCCESS
#include <string.h> //pour strcmp
#include <time.h> //pour rand
#include <ncurses.h> //pour utiliser les inputs
#include "grille.h" //pour mes propres fonctions
#include "pion.h" //pour mes propres fonctions
#include "fonction_jeu.h" //pour mes propres fonctions

Grille * initialise_grille(int n , int m)
{
	Grille *res = (Grille *)malloc(sizeof(Grille));
	if(res == NULL)
	{
		printf("l'espace demander n'a pas été allouer !!!\n");
		exit(1);
	}
	res->longueur = n;
	res->largeur = m;
	res->Matrice = (Element **)malloc(n*sizeof(Element *));
	if(res->Matrice == NULL)
	{
		printf("l'espace demander n'a pas été allouer !!!\n");
		exit(1);
	}
	int i , j ;
	for(i = 0 ; i < n ; i++)
	{
		res->Matrice[i] = (Element *)malloc(m*sizeof(Element));
		if(res->Matrice[i] == NULL)
		{
			printf("l'espace demander n'a pas été allouer !!!\n");
			exit(1);
		}
	}
	for(i = 0 ; i < res->longueur ; i++)
	{
		for(j = 0 ; j < res->largeur ; j++)
		{ 
			if((i == 0) || (j == 0) || (i == (res->longueur - 1)) || (j == (res->largeur - 1)))
			{
				res->Matrice[i][j] = MUR ;
			}
			else
			{
				res->Matrice[i][j] = RIEN ;
			}
		}
	}
	int a , b , c , d , e , f , h , l , o , k;
	a = rand()% (1 , n-1);
	c = rand()%n;
	e = rand()%n;
	b = rand()%m;
	d = rand()%m;
	f = rand()%m;
	h = rand()%n;
	o = rand()%n;
	l = rand()%m;
	k = rand()%m;
	res->Matrice[a][b] = PIEGE ;
	res->Matrice[c][d] = PIEGE ;
	res->Matrice[e][f] = PIEGE ;
	res->Matrice[h][l] = PIEGE ;
	res->Matrice[o][k] = PIEGE ;
	return res;
}

//définition de la fonction desalloue_grille
void desalloue_grille(Grille **L)
{
	int i;
	for(i = 0 ; i < (*L)->longueur ; i++)
	{
		if((*L)->Matrice[i] != NULL)
		{
			free((*L)->Matrice[i]);
			(*L)->Matrice[i] = NULL;
		}
	}
	free((*L)->Matrice);
	(*L)->Matrice = NULL ;
	free(*L);
	*L = NULL;
}

//definition de la fonction grille_vider
void grille_vider(Grille *L)
{
	int i , j ;
	for(i = 0 ; i < L->longueur ; i++)
	{
		for(j = 0 ; j < L->largeur ; j++)
		{
			if((i == 0) || (j == 0) || (i == (L->longueur - 1)) || (j == (L->largeur - 1)))
			{
				L->Matrice[i][j] = MUR ;
			}
			else
			{
				L->Matrice[i][j] = RIEN ;
			}
		}
	}
}
	
//définition de la fonction grille_redessiner
void grille_redessiner( Grille *L)
{ 
	int i , j;
	printf("\33[2J"); /* Efface tout l'ecran */
	printf("\33[H");  /* Deplace le curseur en position (0,0) */
	for(i = 0 ; i < L->longueur ; i++)
	{
		for(j = 0 ; j < L->largeur ; j++)
		{
		        switch (L->Matrice[i][j])
		        {
		            case RIEN:
				 		printf("%s", "\33[42m  \33[0m");  /* Affiche un carré vert */
				 		break;     
			     	case MUR:
						printf("%s", "\33[41m  \33[0m");  /* Affiche un carré rouge */
				 		break;
			      	case PION:
				 		printf("%s", "\33[44m  \33[0m");  /* Affiche un carré bleu */
				 		break;
			     	case PIEGE:
				 		printf("%s", "\33[41m  \33[0m");  /* Affiche un carré rouge*/ 
				 		break;
			        case TRESOR:
			         	printf("%s", "\33[43m  \33[0m");  /* Affiche un carré jaune */
         			 	break;   
			        default:
				 		printf("%s", "\33[42m  \33[0m");  /* Affiche un carré noir*/ 
				 		break;               
		   		}
		}
		printf("\33[1E"); 
	}
	printf("\33[1E");          
}
	

	







































