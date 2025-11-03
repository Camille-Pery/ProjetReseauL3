#ifndef CONNEXION_H
#define CONNEXION_H

#include <netinet/in.h>        
#include "creationMessage.h"

extern char adr_encheres[INET6_ADDRSTRLEN];

message prepareReponse(message recu);
int connexion();
void surveille_adress_perso();


#endif
