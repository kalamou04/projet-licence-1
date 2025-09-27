#ifndef PION_H
#define PION_H

typedef struct grille_s Grille ;

//déclaration du type evenement
typedef enum {HAUT , BAS , GAUCHE , DROITE , ESCP , RIENS} Evennement;

//définition de la structure pion
typedef struct Pion_s {
    int x ; //pour l'indice de la ligne 
    int y ; //pour l'indice de la colonne
    int x_old ; //pour les anciennes coordonnées
    int y_old ; //pour les anciennes coordonnées
} Pion ;

//déclaration de la fonction creer_pion
Pion * creer_pion(int n , int m);

//déclaration de la fonction desalloue_pion
void desalloue_pion(Pion **L);

//déclaration de la fonction placer_pion
void placer_pion(Grille *L , Pion *K);

//décalaration de la fonction pion_deplacer
void pion_deplacer(Grille *L , Pion *P , Evennement *K , int *score) ;

#endif
