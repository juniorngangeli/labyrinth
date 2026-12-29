/*
 * Solveur de labyrinthe BFS (parcours en largeur).
 *
 * Les cases sont visitees par distance croissante depuis l'entree : toutes
 * celles a 1 pas, puis toutes celles a 2 pas, etc. Le premier chemin qui
 * atteint la sortie est donc le plus court.
 */

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "labyrinthe.h"

/* visite[i][j] = 1 si la case (i, j) a deja ete mise dans la file. */
static int visite[MAX][MAX];

/* parent[i][j] = case depuis laquelle on est arrive en (i, j). */
static Position parent[MAX][MAX];

/* File des cases a traiter. Chaque case y entre au plus une fois. */
static Position file[MAX * MAX];

/* Retourne 1 si la sortie est accessible depuis l'entree. */
static int parcourir(void)
{
    const int dx[] = {-1, 1, 0, 0};
    const int dy[] = {0, 0, -1, 1};
    int debut = 0, fin = 0;   /* prochaine case a retirer / a ajouter */

    file[fin++] = entree;
    visite[entree.x][entree.y] = 1;

    while (debut < fin) {
        Position p = file[debut++];   /* la plus ancienne d'abord */

        for (int k = 0; k < 4; k++) {
            int nx = p.x + dx[k];
            int ny = p.y + dy[k];

            if (nx < 0 || nx >= lignes ||
                ny < 0 || ny >= colonnes ||
                lab[nx][ny] == '#' || visite[nx][ny])
                continue;

            visite[nx][ny] = 1;
            parent[nx][ny] = p;

            if (nx == sortie.x && ny == sortie.y)
                return 1;

            file[fin++] = (Position){nx, ny};
        }
    }

    return 0;
}

/* Remonte de la sortie a l'entree en marquant le chemin avec '.'.
 * Retourne le nombre de '.'. */
static int marquerChemin(void)
{
    int longueur = 0;
    Position p = parent[sortie.x][sortie.y];

    while (!(p.x == entree.x && p.y == entree.y)) {
        lab[p.x][p.y] = '.';
        longueur++;
        p = parent[p.x][p.y];
    }

    return longueur;
}

int main(int argc, char *argv[])
{
    const char *fichier = (argc > 1) ? argv[1] : "labyrinth.txt";

    if (!lireLabyrinthe(fichier)) {
        printf("Labyrinthe invalide.\n");
        return 1;
    }

    clock_t debut = clock();
    int trouve = parcourir();
    clock_t fin = clock();

    if (trouve)
        printf("Plus court chemin : %d '.'\n", marquerChemin());
    else
        printf("Aucun chemin trouve.\n");

    printf("\nTemps d'execution : %.6f secondes\n",
           (double)(fin - debut) / CLOCKS_PER_SEC);

    if (trouve) {
        char reponse;

        printf("\nAfficher le chemin ? (o/n) : ");
        fflush(stdout);

        if (scanf(" %c", &reponse) == 1 && reponse == 'o') {
            printf("\n");
            afficher(lab);
        } else {
            printf("\n");
        }
    }

    return 0;
}
