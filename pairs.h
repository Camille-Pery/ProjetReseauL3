#ifndef PAIRS_H
#define PAIRS_H

#include <netinet/in.h>
#include <stdint.h>
#include <stdbool.h>

extern char adr_perso[INET6_ADDRSTRLEN];
extern char cle_perso[INET6_ADDRSTRLEN];
extern uint16_t port_perso;
extern uint16_t id_perso;


typedef struct {
    uint16_t id;
    char adr[INET6_ADDRSTRLEN];
    uint16_t port;
    char cle_pub[113];
} pair;

typedef struct liste_pairs {
    pair p;
    struct liste_pairs* suivant;
} liste_pairs;

extern liste_pairs* pairs;


int get_nb_pairs(); // renvoie le nombre de pairs dans le système
int get_pair_adr(uint16_t id, struct sockaddr_in6* adrso); // remplit ardso avec l'adresse et le port du pair id
int ajouter_pair(uint16_t id, char adr[], uint16_t port, char cle_pub[]);
int suppr_pair(uint16_t id);
uint16_t nouvel_id(); // renvoie un identifiant disponible
uint16_t* lister_pairs(int* nb); // renvoie les identifiants des pairs du système
void free_pairs(); // pour quand on quitte le système
int estLibre(uint16_t id);
bool isIdAvailable(int id);//test si un identifiant est disponible

#endif
