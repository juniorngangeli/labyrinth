#include <stdio.h>
#include <string.h>
#include "labyrinthe.h"

char lab[MAX][MAX + 1];
int lignes = 0;
int colonnes = 0;
Position entree, sortie;

/*
 * Lit le labyrinthe depuis le fichier 'nom' et remplit lab, lignes,
 * colonnes, entree et sortie.
 * Retourne 1 si le labyrinthe est valide, 0 sinon (fichier introuvable,
 * lignes de longueurs differentes, caractere inconnu, trop grand, ou
 * nombre d'entrees/sorties different de 1).
 */
int lireLabyrinthe(const char *nom)
{
    FILE *f = fopen(nom, "r");

    if (f == NULL) {
        printf("Impossible d'ouvrir le fichier.\n");
        return 0;
    }

    /* MAX caracteres + "\r\n" + '\0' */
    char ligne[MAX + 3];
    int nbE = 0, nbS = 0;   /* Nombre d'entrees et de sorties rencontrees */

    while (fgets(ligne, sizeof(ligne), f)) {
        int n = (int)strlen(ligne);

        /* Supprime les fins de ligne Unix ('\n') et Windows ("\r\n"). */
        while (n > 0 &&
              (ligne[n-1] == '\n' ||
               ligne[n-1] == '\r')) {
            ligne[--n] = '\0';
        }

        /* Rejette : trop de lignes, ligne vide, ligne trop longue,
         * ou ligne dont la longueur differe de la premiere. */
        if (lignes >= MAX || n == 0 || n > MAX ||
            (lignes > 0 && n != colonnes)) {
            fclose(f);
            return 0;
        }

        /* La premiere ligne fixe la largeur du labyrinthe. */
        if (lignes == 0)
            colonnes = n;

        /* Verifie chaque caractere et repere l'entree et la sortie. */
        for (int j = 0; j < colonnes; j++) {
            char c = ligne[j];

            if (c != '#' && c != '0' &&
                c != 'E' && c != 'S') {
                fclose(f);
                return 0;
            }

            if (c == 'E') {
                entree = (Position){lignes, j};
                nbE++;
            }

            if (c == 'S') {
                sortie = (Position){lignes, j};
                nbS++;
            }
        }

        strcpy(lab[lignes], ligne);
        lignes++;
    }

    fclose(f);

    /* Valide seulement s'il y a au moins une ligne, une seule entree
     * et une seule sortie. */
    return lignes > 0 && nbE == 1 && nbS == 1;
}

/* Affiche une grille ligne par ligne. */
void afficher(char grille[MAX][MAX + 1])
{
    for (int i = 0; i < lignes; i++)
        printf("%s\n", grille[i]);
}
