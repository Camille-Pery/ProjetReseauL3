#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_SIZE 128

void lire_terminal() {
    char buffer[MAX_INPUT_SIZE];

    // Affiche une invite de commande
    printf("Entrez une commande : ");
    fflush(stdout);
    while (1)
    {
            // Lecture sécurisée avec fgets
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            // Erreur ou fin de fichier (Ctrl-D)
            return;
        }

        // Supprimer le saut de ligne final s'il existe
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        // Comparaison insensible à la casse possible si besoin
        if(strcmp(buffer, "QUIT") == 0){
            printf("J'ai bien lu QUIT\n");
        }
    } 
}
