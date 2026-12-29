// jeu.h : constantes, structures et fonctions communes a tout le projet

#ifndef JEU_H
#define JEU_H

#include <SDL3/SDL.h>

// Taille de la plus grande carte
#define LIGNES_MAX 19
#define COLONNES_MAX 27

// Taille de la fenetre en pixels
#define CASE 32
#define LARGEUR (COLONNES_MAX * CASE)
#define HAUTEUR (LIGNES_MAX * CASE + 50)

#define FANTOMES_MAX 4

// Contenu d'une case de la carte
#define VIDE 0
#define MUR 1
#define GOMME 2

// Directions : la direction opposee est (direction + 2) % 4
#define HAUT 0
#define DROITE 1
#define BAS 2
#define GAUCHE 3

// Ecrans du jeu
#define ACCUEIL 0
#define DIFFICULTE 1
#define PARTIE 2
#define SCORE 3
#define PERDU 4

typedef struct {
    int ligne;
    int colonne;
    int direction;
} Personnage;

typedef struct {
    int carte[LIGNES_MAX][COLONNES_MAX];
    int lignes;
    int colonnes;
    int gommes;             // gommes restantes sur la carte
    int score;
    int vies;
    int nb_fantomes;
    int direction_voulue;   // derniere fleche appuyee
    Personnage pacman;
    Personnage fantomes[FANTOMES_MAX];
} Jeu;

// carte.c (Souhail)
void choisir_difficulte(Jeu *jeu, int niveau);
void creer_carte(Jeu *jeu);

// pacman.c (Abdo)
void placer_personnages(Jeu *jeu);
Personnage avancer(Personnage p, int direction);
int peut_avancer(Jeu *jeu, Personnage p, int direction);
void bouger_pacman(Jeu *jeu);
void verifier_collision(Jeu *jeu);

// fantomes.c (Amara)
void bouger_fantomes(Jeu *jeu);

// sauvegarde.c (Amara)
void sauvegarder(Jeu *jeu);
int charger(Jeu *jeu);
int lire_meilleur_score(void);
void ecrire_meilleur_score(int score);

// affichage.c (Achraf)
void dessiner_accueil(SDL_Renderer *rendu, int choix);
void dessiner_difficulte(SDL_Renderer *rendu, int choix);
void dessiner_partie(SDL_Renderer *rendu, Jeu *jeu, int meilleur);
void dessiner_score(SDL_Renderer *rendu, int meilleur);
void dessiner_perdu(SDL_Renderer *rendu, int score);

#endif
