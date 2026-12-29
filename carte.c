// carte.c : difficulte et carte aleatoire
// Responsable : Souhail

#include <stdlib.h>
#include "jeu.h"

// niveau : 0 = facile, 1 = moyen, 2 = difficile
// Les dimensions de la carte doivent etre impaires.
void choisir_difficulte(Jeu *jeu, int niveau)
{
    if (niveau == 0) {
        jeu->lignes = 11;
        jeu->colonnes = 15;
        jeu->nb_fantomes = 2;
        jeu->vies = 5;
    } else if (niveau == 1) {
        jeu->lignes = 15;
        jeu->colonnes = 21;
        jeu->nb_fantomes = 3;
        jeu->vies = 3;
    } else {
        jeu->lignes = 19;
        jeu->colonnes = 27;
        jeu->nb_fantomes = 4;
        jeu->vies = 2;
    }
}

void creer_carte(Jeu *jeu)
{
    int l, c;

    // 1. Un mur tout autour, et un poteau toutes les deux cases
    for (l = 0; l < jeu->lignes; l++) {
        for (c = 0; c < jeu->colonnes; c++) {
            if (l == 0 || c == 0 || l == jeu->lignes - 1 || c == jeu->colonnes - 1) {
                jeu->carte[l][c] = MUR;
            } else if (l % 2 == 0 && c % 2 == 0) {
                jeu->carte[l][c] = MUR;
            } else {
                jeu->carte[l][c] = GOMME;
            }
        }
    }

    // 2. A cote de chaque poteau : un mur en haut, un mur a gauche, ou rien.
    //    Jamais a droite ni en bas : ainsi aucune zone ne peut etre fermee.
    for (l = 2; l < jeu->lignes - 1; l = l + 2) {
        for (c = 2; c < jeu->colonnes - 1; c = c + 2) {
            int hasard = rand() % 3;
            if (hasard == 0) {
                jeu->carte[l - 1][c] = MUR;
            } else if (hasard == 1) {
                jeu->carte[l][c - 1] = MUR;
            }
        }
    }

    // 3. Pas de gomme sur la case de depart de Pac-Man
    jeu->carte[1][1] = VIDE;

    // 4. On compte les gommes
    jeu->gommes = 0;
    for (l = 0; l < jeu->lignes; l++) {
        for (c = 0; c < jeu->colonnes; c++) {
            if (jeu->carte[l][c] == GOMME) {
                jeu->gommes++;
            }
        }
    }
}
