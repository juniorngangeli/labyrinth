LIBOMP := $(shell brew --prefix libomp)
CFLAGS := -Wall -Wextra
OMPFLAGS := -Xpreprocessor -fopenmp -I$(LIBOMP)/include
LDFLAGS := -L$(LIBOMP)/lib -lomp
COMMUN := labyrinthe.c labyrinthe.h

all: solveur_dfs solveur_bfs

solveur_dfs: solveur_dfs.c $(COMMUN)
	$(CC) $(CFLAGS) $(OMPFLAGS) $< labyrinthe.c -o $@ $(LDFLAGS)

solveur_bfs: solveur_bfs.c $(COMMUN)
	$(CC) $(CFLAGS) $< labyrinthe.c -o $@

clean:
	rm -f solveur_dfs solveur_bfs

.PHONY: all clean
