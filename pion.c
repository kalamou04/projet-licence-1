//déclaration des fonctionnalités supplémentaires
#include <stdio.h> //pour printf
#include <stdlib.h> //pour return EXIT_SUCCESS
#include <string.h> //pour strcmp
#include <time.h> //pour rand
#include <ncurses.h> //pour utiliser les inputs
#include "grille.h" //pour mes propres fonctions
#include "pion.h" //pour mes propres fonctions
#include "fonction_jeu.h" //pour mes propres fonctions

//définition de la fonction creer_pion
Pion * creer_pion(int n , int m)
{
    Pion *res = (Pion *)malloc(sizeof(Pion));
    if(res == NULL)
    {
        printf("L'espace demander n'a pas été allouer !!!\n");
        exit(1);
    }
    res->x = n ;
    res->y = m ;
    res->x_old = n ;
    res->y_old = m ;
    return res;
}

//déclaration de la fonction desalloue_pion
void desalloue_pion(Pion **L)
{
    free((*L));
    (*L) = NULL;
}

//déclaration de la fonction placer_pion
void placer_pion(Grille *L , Pion *K)
{
    L->Matrice[K->x][K->y] = PION ;
    grille_redessiner(L);
}

//Définition de la fonction deplacer_pion
void pion_deplacer(Grille *L , Pion * P , Evennement *K , int * score)
{
    int arret ;
	P->x_old = P->x ;
    P->y_old = P->y ;
	switch(*K)
    	{
    		case HAUT :
    		    P->x = P->x - 1;
    		    break;
    		case BAS :
    		    P->x = P->x + 1;
    		    break;
    		case GAUCHE :
    		    P->y = P->y - 1;
    		    break;
    		case DROITE :
    		    P->y = P->y + 1;
    		    break;
    		case ESCP :
    		    printf("VOULEZ ALLER QUITTER LE JEU !!!\33[1E");
    		    break;
    		case RIENS :
                P->x = P->x_old ;
                P->y = P->y_old ; 
                break ;
            default :
                printf("IMPOSSIBLE !!!!\n");  
    	}
    	if(P->x == 0 || P->y == 0 || P->x == L->longueur -1 || P->y == L->largeur -1)
        {
            printf("Action non valide !!!\33[1E");
            P->x = P->x_old;
            P->y = P->y_old;
            *score = *score ;
        }
        else if(L->Matrice[P->x][P->y] == PIEGE)
        {
            printf("Vous avez heurté un piege ce qui met fin au jeu !!!\33[1E");
            printf("Merci d'avoir essayé mon jeu !!!\33[1E");
            *K = ESCP ; 
        }
        else
        {
        	L->Matrice[P->x_old][P->y_old] = RIEN;
            if(L->Matrice[P->x][P->y] == TRESOR)
            {
                int a , b ; 
                a = rand()%(L->longueur) ;
                b = rand()%(L->largeur) ;
                while(a == 0 || b == 0 || a == L->longueur -1 || b == L->largeur -1 || L->Matrice[a][b] == PIEGE || L->Matrice[a][b] == TRESOR || a == P->x || b == P->y)
                {
                    a = rand()%(L->longueur) ;
                    b = rand()%(L->largeur) ;
                }
                L->Matrice[a][b] = TRESOR ;
                *score = *score + 1 ;
            }
    	    placer_pion(L , P);
        } 
}

