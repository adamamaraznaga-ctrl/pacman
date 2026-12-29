// affichage.c : tout ce qui est dessine a l'ecran
// Responsable : Achraf

#include <stdio.h>
#include <string.h>
#include "jeu.h"

// Ecrit un texte centre. Une lettre SDL fait 8 x 8 pixels, agrandie "taille" fois.
static void ecrire(SDL_Renderer *rendu, const char *texte, int y, int taille)
{
    int x = (LARGEUR - (int)strlen(texte) * 8 * taille) / 2;

    SDL_SetRenderScale(rendu, taille, taille);
    SDL_RenderDebugText(rendu, (float)x / taille, (float)y / taille, texte);
    SDL_SetRenderScale(rendu, 1, 1);
}

// Une ligne de menu : jaune si elle est choisie, blanche sinon
static void ecrire_choix(SDL_Renderer *rendu, const char *texte, int y, int choisi)
{
    if (choisi) {
        SDL_SetRenderDrawColor(rendu, 255, 255, 0, 255);
    } else {
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
    }
    ecrire(rendu, texte, y, 3);
}

static void dessiner_rectangle(SDL_Renderer *rendu, int x, int y, int largeur, int hauteur)
{
    SDL_FRect r = {x, y, largeur, hauteur};
    SDL_RenderFillRect(rendu, &r);
}

// Disque plein : tous les points a une distance <= rayon du centre
static void dessiner_disque(SDL_Renderer *rendu, int cx, int cy, int rayon)
{
    int x, y;
    for (y = -rayon; y <= rayon; y++) {
        for (x = -rayon; x <= rayon; x++) {
            if (x * x + y * y <= rayon * rayon) {
                SDL_RenderPoint(rendu, cx + x, cy + y);
            }
        }
    }
}

void dessiner_accueil(SDL_Renderer *rendu, int choix)
{
    SDL_SetRenderDrawColor(rendu, 255, 255, 0, 255);
    ecrire(rendu, "PAC-MAN", 150, 8);
    ecrire_choix(rendu, "NOUVELLE PARTIE", 340, choix == 0);
    ecrire_choix(rendu, "MEILLEUR SCORE", 400, choix == 1);
}

void dessiner_difficulte(SDL_Renderer *rendu, int choix)
{
    ecrire_choix(rendu, "FACILE", 200, choix == 0);
    ecrire_choix(rendu, "MOYEN", 260, choix == 1);
    ecrire_choix(rendu, "DIFFICILE", 320, choix == 2);
    ecrire_choix(rendu, "PARTIE SAUVEGARDEE", 420, choix == 3);
}

void dessiner_partie(SDL_Renderer *rendu, Jeu *jeu, int meilleur)
{
    int l, c, i, x, y;
    char texte[100];

    // La carte est centree dans la fenetre
    int gauche = (LARGEUR - jeu->colonnes * CASE) / 2;
    int haut = 50 + (HAUTEUR - 50 - jeu->lignes * CASE) / 2;

    // Score et vies
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
    sprintf(texte, "SCORE %d   MEILLEUR %d   VIES %d", jeu->score, meilleur, jeu->vies);
    ecrire(rendu, texte, 17, 2);

    // Murs et gommes
    for (l = 0; l < jeu->lignes; l++) {
        for (c = 0; c < jeu->colonnes; c++) {
            x = gauche + c * CASE;
            y = haut + l * CASE;
            if (jeu->carte[l][c] == MUR) {
                SDL_SetRenderDrawColor(rendu, 0, 0, 200, 255);
                dessiner_rectangle(rendu, x, y, CASE, CASE);
            } else if (jeu->carte[l][c] == GOMME) {
                SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
                dessiner_rectangle(rendu, x + 14, y + 14, 4, 4);
            }
        }
    }

    // Pac-Man : un disque jaune
    x = gauche + jeu->pacman.colonne * CASE + CASE / 2;
    y = haut + jeu->pacman.ligne * CASE + CASE / 2;
    SDL_SetRenderDrawColor(rendu, 255, 255, 0, 255);
    dessiner_disque(rendu, x, y, 13);

    // Fantomes : un disque et un rectangle rouges, deux yeux blancs
    for (i = 0; i < jeu->nb_fantomes; i++) {
        x = gauche + jeu->fantomes[i].colonne * CASE + CASE / 2;
        y = haut + jeu->fantomes[i].ligne * CASE + CASE / 2;
        SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
        dessiner_disque(rendu, x, y, 12);
        dessiner_rectangle(rendu, x - 12, y, 25, 13);
        SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
        dessiner_rectangle(rendu, x - 7, y - 5, 5, 5);
        dessiner_rectangle(rendu, x + 3, y - 5, 5, 5);
    }
}

void dessiner_score(SDL_Renderer *rendu, int meilleur)
{
    char texte[50];

    SDL_SetRenderDrawColor(rendu, 255, 255, 0, 255);
    ecrire(rendu, "MEILLEUR SCORE", 200, 4);
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
    sprintf(texte, "%d", meilleur);
    ecrire(rendu, texte, 300, 6);
}

void dessiner_perdu(SDL_Renderer *rendu, int score)
{
    char texte[50];

    SDL_SetRenderDrawColor(rendu, 255, 0, 0, 255);
    ecrire(rendu, "PERDU", 200, 8);
    SDL_SetRenderDrawColor(rendu, 255, 255, 255, 255);
    sprintf(texte, "SCORE %d", score);
    ecrire(rendu, texte, 340, 4);
}
