# Solveur de labyrinthe (DFS et BFS)

Deux programmes en C qui cherchent un chemin dans un labyrinthe, pour comparer
le parcours en profondeur (DFS) et le parcours en largeur (BFS).

| Programme | Méthode | Résultat |
|---|---|---|
| `solveur_dfs` | 4 recherches en profondeur en parallèle (OpenMP) | un chemin par thread |
| `solveur_bfs` | une recherche en largeur, sans threads | le plus court chemin |

## Prérequis

Le `Makefile` est prévu pour macOS, avec [Homebrew](https://brew.sh) et la
bibliothèque OpenMP :

```sh
xcode-select --install   # compilateur et make, si absents
brew install libomp
```

## Compilation

```sh
make          # construit les deux programmes
make clean    # les supprime
```

## Utilisation

```sh
./solveur_dfs                      # lit labyrinth.txt
./solveur_bfs
./solveur_bfs .labyrinth.txt       # ou un autre fichier
```

Le nombre de `.` de chaque chemin, c'est-à-dire le nombre de cases entre
l'entrée et la sortie, est affiché en premier. La grille n'est affichée qu'à la
demande.

Résultats pour `labyrinth.txt` :

| Recherche | Ordre des directions | `.` |
|---|---|---|
| DFS, thread 1 | haut, bas, gauche, droite | 375 |
| DFS, thread 2 | droite, gauche, bas, haut | 351 |
| DFS, thread 3 | bas, droite, haut, gauche | 263 |
| DFS, thread 4 | gauche, haut, droite, bas | 703 |
| BFS | sans effet sur la longueur | **183** |

## Format d'un labyrinthe

| Caractère | Signification |
|---|---|
| `#` | mur |
| `0` | case libre |
| `E` | entrée (exactement une) |
| `S` | sortie (exactement une) |

Toutes les lignes ont la même longueur. La taille maximale est de 100 lignes
sur 100 colonnes. Exemple :

```
#####
#E00#
#0#0#
#S00#
#####
```

## DFS ou BFS ?

- **DFS** (*Depth-First Search*) : on suit un couloir le plus loin possible et on
  ne recule que dans les impasses. Le chemin trouvé dépend de l'ordre des
  directions et n'est pas forcément le plus court.
- **BFS** (*Breadth-First Search*) : on visite toutes les cases à 1 pas, puis à
  2 pas, etc. Le premier chemin qui atteint la sortie est le plus court.

## Fichiers

| Fichier | Rôle |
|---|---|
| `labyrinthe.h`, `labyrinthe.c` | lecture et affichage, communs aux deux programmes |
| `solveur_dfs.c` | recherche DFS parallèle |
| `solveur_bfs.c` | recherche BFS |
| `Makefile` | compilation |
| `labyrinth.txt` | labyrinthe par défaut (41 × 81) |
| `.labyrinth.txt` | petit labyrinthe de test |
