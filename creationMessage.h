#ifndef CREATION_MESSAGE_H
#define CREATION_MESSAGE_H

#include "gestionMessage.h"

message demandeConnexion ();
message demandeInfo(int id, char *ip , int port, char* cle);
message envoieInfo(int id, char *ip , int port);
message demandeID(int id, char *ip , int port, char* cle);
message acceptID();
message refuseID(int id);
message demandeInfo(int id, char *ip , int port, char* cle);
message code7(int id, char *ip , int port, int nb);

#endif
