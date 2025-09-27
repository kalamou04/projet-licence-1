//déclaration des fonctionnalités supplémentaires
#include <stdio.h> //pour printf
#include <stdlib.h> //pour return EXIT_SUCCESS
#include <string.h> //pour strcmp
#include <time.h> //pour rand
#include <ncurses.h> //pour utiliser les inputs
#include "grille.h" //pour mes propres fonctions
#include "pion.h" //pour mes propres fonctions
#include "fonction_jeu.h" //pour mes propres fonctions


//définition de la fonction pion_deplacer
void pion_en_action(Grille *L , int option)
{
    int i , j , n , m;
    n = -1;
    m = -1;
    for(i = 0 ; i < L->longueur ; i++)
    {
        for(j = 0 ; j < L->largeur ; j++)
        {
            if(L->Matrice[i][j] == PION)
            {
                n = i ;
                m = j ;
                L->Matrice[i][j] = RIEN;
                break;
            }
        }
    }
    Pion *nouveau = creer_pion(n , m);
    if( n == -1 || m == -1)
    {
        printf("Pas de pion dans la grille !!!\n");
        desalloue_pion(&nouveau);
        exit(1);
    }
    int a , b ; 
    a = rand()%(L->longueur) ;
    b = rand()%(L->largeur) ;
    while(a == 0 || b == 0 || a == L->longueur -1 || b == L->largeur -1 || L->Matrice[a][b] == PIEGE)
    {
        a = rand()%(L->longueur) ;
        b = rand()%(L->largeur) ;
    }
    L->Matrice[a][b] = TRESOR ;
    Evennement res;
    int score = 0 ;
    int direction;          /* Récupération de la saisie clavie, valeur # pour fin de boucle*/
    /* Initialisation de ncurses et du clavier(4 lignes)*/
    initscr();
    raw();
    keypad(stdscr, TRUE);
    noecho();
    halfdelay(10);  /* Temps d'exécution max de getch à 1/10ème de seconde */
    res = RIENS ;
    int ch;          /* Récupération de la saisie clavie, valeur # pour fin de boucle */
    int ch_dern = -1;  /* Sauvegarde de la dernière saisie */
    int test_touche; /* Vaut ch ou ch_dern suivant l'option du jeu */
    /* Initialisation de ncurses et du clavier(4 lignes)*/
    initscr();
    raw();
    keypad(stdscr, TRUE);
    noecho();
    halfdelay(1);  /* Temps d'exécution max de getch à 1/10ème de seconde */
    ch_dern = -2;    /* Pour permettre le premier affichage */
    do
    {
	    ch = getch(); /* Si aucune touche utilisée, getch renvoie -1 */   
	    if (ch_dern == -2)
	    { 
            /* Affichage une première fois au début */
            grille_redessiner(L);        
		    printf("Pour jouer: utiliser les flèches (ESC pour Sortir)\33[1E\33[1E");
		    fflush(stdout);  
		    ch_dern = -1; 
	    }
	    if (ch!=-1)
        {
	      if (ch != ch_dern)
	      {
	      	ch_dern = ch;
	      }
	    }
	    if ( (ch != -1) || ( (ch == -1) && (option == 2) ) )
	    {  

            if (option == 1)
            {
                test_touche = ch;      /* Si on teste ch, le pion est en attente du joueur à chaque instant */
            }
            else
            {
                test_touche = ch_dern; /* Si on teste ch_dern, le pion continue à avancer */
            }       
            switch(test_touche)
            {  
                    
                case KEY_UP:   /* Ces constantes sont dans ncurses pour correspondre aux codes de touches */ 
                    printf("La derniere touche utilisée est: Up Arrow\33[1E");         
                    res = HAUT;
                    break;
                case KEY_DOWN:
                    printf("La derniere touche utilisée est: Down Arrow\33[1E");        
                    res = BAS;
                    break;
                case KEY_LEFT:
                    printf("La derniere touche utilisée est: Left Arrow\33[1E"); 
                    res = GAUCHE;
                    break; 
                case KEY_RIGHT:
                    printf("La derniere touche utilisée est: Right Arrow\33[1E"); 
                    res = DROITE;
                    break;
                case 27:  /* Code de la touche ESC-Echap */
                    printf("La derniere touche utilisée est: ESC\33[1E");
                    res = ESCP;
                    break;
                default:
                    res = RIENS ;
                    break;
            
            }
            if (res != ESCP)
            {
                pion_deplacer(L , nouveau , &res , &score);
                printf("SCORE = %d\33[1E",score);
                printf("Pour changer la couleur du carré: utiliser les flèches (ESC pour Sortir)\33[1E\33[1E");
            }
            fflush(stdout);  /* Force l'affichage complet des commandes précédentes */
        }

    } 
    while (res != ESCP);  
    printf("\n\nAu revoir !\n");            
    printf("\33[1EAppuyez sur une touche pour sortir\33[1E\n");     
    do
    {
      ch = getch();
    } while(ch == -1);
    endwin(); /* Doit obligatoirement etre mis en fin de programme pour remettre le terminal en etat */    
}
