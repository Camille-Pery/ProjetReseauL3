#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include "connexion.h"
#include "pairs.h"
#include "ventes.h"
#include "reseaux.h"

int main(int argc, char**args){

    if(argc < 3){
        printf("Usage %s <port> <id>\n", args[0]);
        exit(EXIT_FAILURE);
    }

    port_perso = (uint16_t)atoi(args[1]);
    id_perso = (uint16_t)atoi(args[2]);

    //init_perso();

    pthread_t thread;
    if (pthread_create(&thread, NULL, surveille_adress_perso, NULL)){
        perror("pthread_create");
    }
    
    SSL_library_init();

    connexion();

    free_pairs();
    free_ventes();
    return EXIT_SUCCESS;
}
