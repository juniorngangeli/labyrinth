/*
 * Solveur de labyrinthe DFS parallele (OpenMP).
 *
 * Plusieurs threads cherchent chacun leur propre chemin avec un parcours
 * en profondeur recursif, en essayant les directions dans un ordre
 * different. Aucun ne s'arrete quand un autre trouve la sortie. A la fin,
 * le nombre de '.' de chaque chemin est affiche ; les grilles, ou le
 * chemin est marque avec des '.', ne le sont qu'a la demande.
 *
 * Remarque : un DFS trouve un chemin, pas forcement le plus court, et deux
 * threads peuvent trouver le meme.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>
#include "labyrinthe.h"

#define NB_THREADS 4  /* Nombre de recherches independantes */

/* Etat propre a une recherche. Rien n'est partage en ecriture entre les
 * threads : aucun verrou n'est donc necessaire. */
typedef struct {
    int visite[MAX][MAX];       /* 1 si la case a deja ete atteinte */
    char chemin[MAX][MAX + 1];  /* copie de lab, chemin marque avec '.' */
    int trouve;                 /* 1 si la sortie a ete atteinte */
    int longueur;               /* nombre de '.' du chemin */
} Explorateur;

Explorateur explorateurs[NB_THREADS];

/* Deplacements possibles. */
#define HAUT   {-1, 0}
#define BAS    { 1, 0}
#define GAUCHE { 0, -1}
#define DROITE { 0, 1}

/* Ordre dans lequel chaque recherche essaie les directions. */
const Position ordres[NB_THREADS][4] = {
    {HAUT,   BAS,    GAUCHE, DROITE},
    {DROITE, GAUCHE, BAS,    HAUT},
    {BAS,    DROITE, HAUT,   GAUCHE},
    {GAUCHE, HAUT,   DROITE, BAS},
};

/*
 * Explore recursivement le labyrinthe a partir de la case (x, y), pour
 * l'explorateur 'e', en suivant l'ordre de directions 'ordre'.
 *
 * Retourne 1 si la sortie est atteinte depuis cette case. En remontant de
 * la recursion, chaque case du chemin est alors marquee avec '.'.
 */
int explorer(Explorateur *e, const Position ordre[4], int x, int y)
{
    if (x == sortie.x && y == sortie.y)
        return 1;

    for (int k = 0; k < 4; k++) {
        int nx = x + ordre[k].x;
        int ny = y + ordre[k].y;

        /* Ignore les voisins hors de la grille, les murs et les cases
         * deja visitees. */
        if (nx < 0 || nx >= lignes ||
            ny < 0 || ny >= colonnes ||
            lab[nx][ny] == '#' || e->visite[nx][ny])
            continue;

        e->visite[nx][ny] = 1;

        if (explorer(e, ordre, nx, ny)) {
            /* L'entree 'E' et la sortie 'S' gardent leur caractere. */
            if (lab[nx][ny] == '0') {
                e->chemin[nx][ny] = '.';
                e->longueur++;
            }
            return 1;
        }
    }

    return 0;
}

/* Retourne 1 si les deux explorateurs ont trouve le meme chemin. */
int memeChemin(const Explorateur *a, const Explorateur *b)
{
    for (int i = 0; i < lignes; i++)
        if (strcmp(a->chemin[i], b->chemin[i]) != 0)
            return 0;

    return 1;
}

/* Affiche une ligne par recherche, sans les grilles. Signale les chemins
 * identiques a un precedent. Retourne le nombre de chemins trouves. */
int afficherResume(void)
{
    int nbTrouves = 0;

    printf("RESULTATS\n\n");

    for (int t = 0; t < NB_THREADS; t++) {
        Explorateur *e = &explorateurs[t];

        if (!e->trouve) {
            printf("Thread %d : aucun chemin\n", t + 1);
            continue;
        }

        nbTrouves++;
        printf("Thread %d : %d '.'", t + 1, e->longueur);

        for (int p = 0; p < t; p++) {
            if (explorateurs[p].trouve && memeChemin(e, &explorateurs[p])) {
                printf(" (identique au thread %d)", p + 1);
                break;
            }
        }

        printf("\n");
    }

    return nbTrouves;
}

/* Affiche, a la demande, la grille du thread choisi par l'utilisateur.
 * S'arrete sur 0, sur une saisie non numerique ou en fin d'entree. */
void proposerAffichage(void)
{
    int choix;

    for (;;) {
        printf("\nAfficher le chemin de quel thread ? (1-%d, 0 pour quitter) : ",
               NB_THREADS);
        fflush(stdout);

        if (scanf("%d", &choix) != 1 || choix == 0)
            break;

        if (choix < 1 || choix > NB_THREADS ||
            !explorateurs[choix - 1].trouve) {
            printf("Choix invalide.\n");
            continue;
        }

        printf("\n");
        afficher(explorateurs[choix - 1].chemin);
    }

    printf("\n");
}

int main(int argc, char *argv[])
{
    /* Fichier passe en argument, sinon "labyrinth.txt" par defaut. */
    const char *fichier = (argc > 1) ? argv[1] : "labyrinth.txt";

    if (!lireLabyrinthe(fichier)) {
        printf("Labyrinthe invalide.\n");
        return 1;
    }

    double debut = omp_get_wtime();

    /* Une iteration par recherche : les NB_THREADS recherches sont toutes
     * faites, meme si OpenMP fournit moins de threads. */
    #pragma omp parallel for num_threads(NB_THREADS) schedule(static, 1)
    for (int t = 0; t < NB_THREADS; t++) {
        Explorateur *e = &explorateurs[t];

        memcpy(e->chemin, lab, sizeof(lab));

        /* L'entree est le point de depart : elle est deja visitee. */
        e->visite[entree.x][entree.y] = 1;

        e->trouve = explorer(e, ordres[t], entree.x, entree.y);
    }

    double fin = omp_get_wtime();

    int nbTrouves = afficherResume();

    printf("\nTemps d'execution : %.6f secondes\n",
           fin - debut);

    if (nbTrouves > 0)
        proposerAffichage();

    return 0;
}
