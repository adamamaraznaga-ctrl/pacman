// pacman.c : deplacement de Pac-Man, gommes et collisions
// Responsable : Abdo

#include "jeu.h"

// Pac-Man en haut a gauche, les fantomes dans les autres coins et au centre
void placer_personnages(Jeu *jeu)
{
    int bas = jeu->lignes - 2;
    int droite = jeu->colonnes - 2;

    jeu->pacman = (Personnage){1, 1, DROITE};
    jeu->direction_voulue = DROITE;

    jeu->fantomes[0] = (Personnage){bas, droite, HAUT};
    jeu->fantomes[1] = (Personnage){bas, 1, HAUT};
    jeu->fantomes[2] = (Personnage){1, droite, BAS};
    jeu->fantomes[3] = (Personnage){9, 13, HAUT};   // centre de la grande carte
}

// Renvoie le personnage deplace d'une case
Personnage avancer(Personnage p, int direction)
{
    p.direction = direction;
    if (direction == HAUT) {
        p.ligne--;
    } else if (direction == BAS) {
        p.ligne++;
    } else if (direction == GAUCHE) {
        p.colonne--;
    } else {
        p.colonne++;
    }
    return p;
}

// Renvoie 1 si la case suivante n'est pas un mur, 0 sinon
int peut_avancer(Jeu *jeu, Personnage p, int direction)
{
    Personnage suivant = avancer(p, direction);
    return jeu->carte[suivant.ligne][suivant.colonne] != MUR;
}

void bouger_pacman(Jeu *jeu)
{
    // On tourne si c'est possible, sinon on continue tout droit
    if (peut_avancer(jeu, jeu->pacman, jeu->direction_voulue)) {
        jeu->pacman.direction = jeu->direction_voulue;
    }
    if (peut_avancer(jeu, jeu->pacman, jeu->pacman.direction)) {
        jeu->pacman = avancer(jeu->pacman, jeu->pacman.direction);
    }

    // Manger la gomme
    if (jeu->carte[jeu->pacman.ligne][jeu->pacman.colonne] == GOMME) {
        jeu->carte[jeu->pacman.ligne][jeu->pacman.colonne] = VIDE;
        jeu->gommes--;
        jeu->score = jeu->score + 10;
    }
}

// Si un fantome est sur la meme case que Pac-Man, on perd une vie
void verifier_collision(Jeu *jeu)
{
    int i;
    int touche = 0;

    for (i = 0; i < jeu->nb_fantomes; i++) {
        if (jeu->fantomes[i].ligne == jeu->pacman.ligne &&
            jeu->fantomes[i].colonne == jeu->pacman.colonne) {
            touche = 1;
        }
    }
    if (touche == 1) {
        jeu->vies--;
        placer_personnages(jeu);
    }
}
