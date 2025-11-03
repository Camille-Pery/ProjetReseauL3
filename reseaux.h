#ifndef RESEAUX_H
#define RESEAUX_H

#include "gestionMessage.h"

void init_encheres(char adr_encheres[INET6_ADDRSTRLEN], uint16_t port_encheres);
void init_liaison(char* adr_liaison, uint16_t port_liaison);
void init_perso();
int diffusion_liaison(message mess);
int diffusion_encheres(message mess);
int envoi_tcp(struct sockaddr_in6 *adrso, message mess);
int envoi_tcp_par_id(uint16_t id, message mess);
int reception_tcp(message* mess);
int envoi_udp(struct sockaddr_in6 *adrso, message mess);
int envoi_udp_par_id(uint16_t id, message mess);
int reception_udp_timeout(message *mess, int t, struct sockaddr_in6* adr_src);
int reception_udp(message* mess, struct sockaddr_in6* adr_src);

#endif
