// fantomes.c : deplacement des fantomes (intelligence simple)
// Responsable : Amara

#include <stdlib.h>
#include "jeu.h"

// Nombre de cases entre un personnage et Pac-Man, sans compter les murs
static int distance(Jeu *jeu, Personnage p)
{
    return abs(p.ligne - jeu->pacman.ligne) + abs(p.colonne - jeu->pacman.colonne);
}

void bouger_fantomes(Jeu *jeu)
{
    int i, d;

    for (i = 0; i < jeu->nb_fantomes; i++) {
        Personnage f = jeu->fantomes[i];
        int demi_tour = (f.direction + 2) % 4;
        int possibles[4];
        int nb = 0;
        int choix = demi_tour;   // utilise seulement dans un cul-de-sac

        // Directions sans mur, sauf le demi-tour
        for (d = 0; d < 4; d++) {
            if (d != demi_tour && peut_avancer(jeu, f, d)) {
                possibles[nb] = d;
                nb++;
            }
        }

        if (nb > 0) {
            // Une direction au hasard
            choix = possibles[rand() % nb];

            // Une fois sur deux : celle qui rapproche le plus de Pac-Man
            if (rand() % 2 == 0) {
                for (d = 0; d < nb; d++) {
                    if (distance(jeu, avancer(f, possibles[d])) <
                        distance(jeu, avancer(f, choix))) {
                        choix = possibles[d];
                    }
                }
            }
        }
        jeu->fantomes[i] = avancer(f, choix);
    }
}
