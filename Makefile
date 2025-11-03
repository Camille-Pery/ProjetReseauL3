# Nom de l'exécutable final
EXEC = main

# Fichiers source
SRC = main.c connexion.c gestionMessage.c creationMessage.c pairs.c ventes.c reseaux.c ecoute.c

# Fichiers objets générés (.o)
OBJ = $(SRC:.c=.o)

# Options de compilation
CFLAGS = -Wall -Wextra -std=c99 -pthread

LDFLAGS = -lssl -lcrypto

# Commande de compilation
CC = gcc

# Règle principale
all: $(EXEC)

# Lien de l'exécutable
$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(LDFLAGS)

# Compilation des .c en .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f *.o $(EXEC)

# Raccourci pour clean + rebuild
re: clean all
