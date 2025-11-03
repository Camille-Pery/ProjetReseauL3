#include <stdint.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include "pairs.h"

char adr_perso[INET6_ADDRSTRLEN];
char cle_perso[INET6_ADDRSTRLEN]="cle";//à modifier en taille
uint16_t port_perso;
uint16_t id_perso;

liste_pairs* pairs = NULL;
int nb_pairs = 0;

uint16_t nouvel_id(){
    uint16_t id = id_perso+1;
    for(liste_pairs* lst = pairs; lst != NULL; lst = lst->suivant) if(lst->p.id >= id) id = lst->p.id+1;
    return id;
}

bool isIdAvailable(int id){
    liste_pairs* actual=pairs;
    //on regarde pour chaque pair connue s'il à le même id que l'id envoyé
    while(actual !=NULL){
        if (actual->p.id==id){
            return false;
        }
        actual=actual->suivant;
    }
    //on vérifie que l'on a pas le même id que l'id envoyé
    return (id_perso!=id);
}

int get_nb_pairs(){
    return nb_pairs;
}

uint16_t* lister_pairs(int* nb){
    uint16_t* l = (uint16_t*)malloc(nb_pairs*sizeof(uint16_t));
    int i = 0;
    for(liste_pairs* lst = pairs; lst != NULL; lst = lst->suivant){
        l[i] = lst->p.id;
        i++;
    }
    *nb = nb_pairs;
    return l;
}

int get_pair_adr(uint16_t id, struct sockaddr_in6* adrso){
    for(liste_pairs* lst = pairs; lst != NULL; lst = lst->suivant){
        if(lst->p.id == id){
            memset(adrso, 0, sizeof(*adrso));
            adrso->sin6_family = AF_INET6;
            adrso->sin6_port = htons(lst->p.port);
            inet_pton(AF_INET6, lst->p.adr, &adrso->sin6_addr);
            return 0;
        }
    }
    return -1;
}

int ajouter_pair(uint16_t id, char adr[], uint16_t port, char cle_pub[]){
    liste_pairs* lst = (liste_pairs*)malloc(sizeof(liste_pairs));
    lst->p.id = id;
    printf("p.id : %d ET id : %d\n", lst->p.id, id);
    memcpy(lst->p.adr, adr, 16);
    lst->p.port = port;
    memcpy(lst->p.cle_pub, cle_pub, 113);
    lst->suivant = pairs;
    pairs = lst;
    nb_pairs++;
    return 0;
}

int suppr_pair(uint16_t id){
    if(pairs == NULL) return -1; // pair non trouvé
    if(pairs->p.id == id){
        liste_pairs* s = pairs->suivant;
        free(pairs);
        pairs = s;
        return 0;
    }
    for(liste_pairs* lst = pairs; lst->suivant != NULL; lst = lst->suivant){
        if(lst->suivant->p.id == id){
            liste_pairs* s = lst->suivant->suivant;
            free(lst->suivant);
            lst->suivant = s;
            return 0;
        }
    }
    return -1; // pair non trouvé
}

void free_pairs(){
    while(pairs != NULL){
        suppr_pair(pairs->p.id);
    }
}

int estLibre(uint16_t id){
    for(liste_pairs* lst = pairs; lst->suivant != NULL; lst = lst->suivant){
        if(lst->p.id == id){
            return 0;
        }
    }
    return 1;
}
