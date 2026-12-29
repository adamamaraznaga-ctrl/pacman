// sauvegarde.c : sauvegarde de la partie et meilleur score
// Responsable : Amara

#include <stdio.h>
#include "jeu.h"

// Ecrit toute la structure Jeu dans un fichier binaire
void sauvegarder(Jeu *jeu)
{
    FILE *f = fopen("partie.dat", "wb");
    if (f != NULL) {
        fwrite(jeu, sizeof(Jeu), 1, f);
        fclose(f);
    }
}

// Renvoie 1 si une partie a ete chargee, 0 sinon
int charger(Jeu *jeu)
{
    int nb_lus;
    FILE *f = fopen("partie.dat", "rb");
    if (f == NULL) {
        return 0;
    }
    nb_lus = fread(jeu, sizeof(Jeu), 1, f);
    fclose(f);
    return nb_lus == 1;
}

int lire_meilleur_score(void)
{
    int score = 0;
    FILE *f = fopen("meilleur_score.txt", "r");
    if (f != NULL) {
        if (fscanf(f, "%d", &score) != 1) {
            score = 0;
        }
        fclose(f);
    }
    return score;
}

void ecrire_meilleur_score(int score)
{
    FILE *f = fopen("meilleur_score.txt", "w");
    if (f != NULL) {
        fprintf(f, "%d\n", score);
        fclose(f);
    }
}
