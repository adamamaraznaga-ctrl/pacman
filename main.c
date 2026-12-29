// main.c : fenetre, clavier et boucle de jeu
// Responsable : Jelloul

#include <stdlib.h>
#include <time.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "jeu.h"

// Temps entre deux deplacements, en millisecondes
#define TEMPS_PACMAN 150
#define TEMPS_FANTOMES 220

int main(int argc, char *argv[])
{
    SDL_Window *fenetre = NULL;
    SDL_Renderer *rendu = NULL;
    SDL_Event evenement;
    Jeu jeu = {0};
    int ecran = ACCUEIL;
    int choix = 0;                  // ligne choisie dans un menu
    int nb_choix = 2;               // nombre de lignes du menu
    int continuer = 1;
    int meilleur = lire_meilleur_score();
    Uint64 dernier_pacman = 0;      // moment du dernier deplacement
    Uint64 dernier_fantomes = 0;

    (void)argc;                     // parametres non utilises
    (void)argv;
    srand(time(NULL));

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Erreur SDL : %s", SDL_GetError());
        return 1;
    }
    if (!SDL_CreateWindowAndRenderer("Pac-Man", LARGEUR, HAUTEUR, 0, &fenetre, &rendu)) {
        SDL_Log("Erreur fenetre : %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    while (continuer) {

        // 1. Le clavier
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_EVENT_QUIT) {
                continuer = 0;
            }
            if (evenement.type == SDL_EVENT_KEY_DOWN) {
                int touche = evenement.key.key;

                if (touche == SDLK_ESCAPE) {
                    ecran = ACCUEIL;
                    choix = 0;
                } else if (ecran == ACCUEIL || ecran == DIFFICULTE) {
                    nb_choix = (ecran == ACCUEIL) ? 2 : 4;
                    if (touche == SDLK_UP && choix > 0) {
                        choix--;
                    } else if (touche == SDLK_DOWN && choix < nb_choix - 1) {
                        choix++;
                    } else if (touche == SDLK_RETURN && ecran == ACCUEIL) {
                        ecran = (choix == 0) ? DIFFICULTE : SCORE;
                        choix = 0;
                    } else if (touche == SDLK_RETURN && choix == 3) {
                        if (charger(&jeu)) {
                            ecran = PARTIE;
                        }
                    } else if (touche == SDLK_RETURN) {
                        choisir_difficulte(&jeu, choix);
                        creer_carte(&jeu);
                        placer_personnages(&jeu);
                        jeu.score = 0;
                        ecran = PARTIE;
                    }
                } else if (ecran == PARTIE) {
                    if (touche == SDLK_UP) {
                        jeu.direction_voulue = HAUT;
                    } else if (touche == SDLK_DOWN) {
                        jeu.direction_voulue = BAS;
                    } else if (touche == SDLK_LEFT) {
                        jeu.direction_voulue = GAUCHE;
                    } else if (touche == SDLK_RIGHT) {
                        jeu.direction_voulue = DROITE;
                    } else if (touche == SDLK_S) {
                        sauvegarder(&jeu);
                        ecran = ACCUEIL;
                        choix = 0;
                    }
                } else if (touche == SDLK_RETURN) {
                    ecran = ACCUEIL;
                    choix = 0;
                }
            }
        }

        // 2. Les deplacements
        if (ecran == PARTIE) {
            Uint64 maintenant = SDL_GetTicks();

            if (maintenant - dernier_pacman >= TEMPS_PACMAN) {
                bouger_pacman(&jeu);
                verifier_collision(&jeu);
                dernier_pacman = maintenant;
            }
            if (maintenant - dernier_fantomes >= TEMPS_FANTOMES) {
                bouger_fantomes(&jeu);
                verifier_collision(&jeu);
                dernier_fantomes = maintenant;
            }

            // Toutes les gommes sont mangees : nouvelle carte
            if (jeu.gommes == 0) {
                creer_carte(&jeu);
                placer_personnages(&jeu);
            }
            if (jeu.vies == 0) {
                ecran = PERDU;
                if (jeu.score > meilleur) {
                    meilleur = jeu.score;
                    ecrire_meilleur_score(meilleur);
                }
            }
        }

        // 3. Le dessin
        SDL_SetRenderDrawColor(rendu, 0, 0, 0, 255);
        SDL_RenderClear(rendu);
        if (ecran == ACCUEIL) {
            dessiner_accueil(rendu, choix);
        } else if (ecran == DIFFICULTE) {
            dessiner_difficulte(rendu, choix);
        } else if (ecran == PARTIE) {
            dessiner_partie(rendu, &jeu, meilleur);
        } else if (ecran == SCORE) {
            dessiner_score(rendu, meilleur);
        } else {
            dessiner_perdu(rendu, jeu.score);
        }
        SDL_RenderPresent(rendu);
        SDL_Delay(16);              // environ 60 images par seconde
    }

    SDL_DestroyRenderer(rendu);
    SDL_DestroyWindow(fenetre);
    SDL_Quit();
    return 0;
}
