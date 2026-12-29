/*
 * Partie commune aux solveurs DFS et BFS : lecture et affichage.
 *
 * Le labyrinthe est lu depuis un fichier texte ou chaque caractere vaut :
 *   '#' : mur
 *   '0' : case libre
 *   'E' : entree (exactement une)
 *   'S' : sortie (exactement une)
 */

#ifndef LABYRINTHE_H
#define LABYRINTHE_H

#define MAX 100   /* Taille maximale du labyrinthe (lignes et colonnes) */

/* Coordonnees d'une case : x = numero de ligne, y = numero de colonne. */
typedef struct {
    int x;
    int y;
} Position;

/* Grille du labyrinthe (+1 par ligne pour le '\0' de fin de chaine). */
extern char lab[MAX][MAX + 1];

/* Dimensions reelles du labyrinthe lu. */
extern int lignes;
extern int colonnes;

extern Position entree, sortie;

/* Retourne 1 si le labyrinthe du fichier 'nom' est valide, 0 sinon. */
int lireLabyrinthe(const char *nom);

/* Affiche une grille ligne par ligne. */
void afficher(char grille[MAX][MAX + 1]);

#endif
