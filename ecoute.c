#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <errno.h>
#include <sys/time.h>
#include <sys/select.h>
#include <net/if.h>
#include "gestionMessage.h"
#include "pairs.h"
#include "ventes.h"
#include "reseaux.h"
#include "connexion.h"
#include <pthread.h>

void* ecoute_tcp(void* arg){
    message recu;
    while(1){
        if(reception_tcp(&recu) == 0){
            // S'occuper du message...
            freeMessage(recu);
        }
    }
    return NULL;
}

void* ecoute_udp(void* arg){
    message recu;
    struct sockaddr_in6 adr_src;
    while(1){
        if(reception_udp(&recu, &adr_src) == 0){
            // S'occuper du message...
            freeMessage(recu);
        }
    }
    return NULL;
}
