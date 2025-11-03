#include "creationMessage.h"

message general(int code, int id , int lmess, char* mess, int lsig, char* sig, char* ip, int port, char* cle, int numv, int prix, int nb){
    message res = initialiseMessage();
    res.CODE = code;
    if(id != -1){
        res.ID = id;
    }
    if(lmess != -1){
        res.LMESS = lmess;
        char *message=malloc(sizeof(char)*lmess);
        strncpy(message, mess, lmess);
        res.MESS=message;
    }
    if(lsig != -1){
        res.LSIG = lsig;
        char *signal=malloc(sizeof(char)*lsig);
        strncpy(signal, sig, lsig);
        res.SIG=signal;
    }
    if(ip != NULL){
        strncpy(res.IP, ip, sizeof(char)*16);
    }
    if(port != -1){
        res.PORT = port;
    }
    if(cle != NULL){
        strncpy(res.CLE, cle, sizeof(char)*113);
    }
    if(numv != -1){
        res.NUMV = numv;
    }
    if(prix != -1){
        res.PRIX = prix;
    }
    if(nb != -1){
        res.NB = nb;
    }
    return res;
}

message validation(int id, int lmess, char* mess, int lsig, char* sig){
   return general(1, id, lmess, mess, lsig, sig, NULL, -1, NULL, -1, -1, -1);
}

message code2(int id, int lmess, char* mess, int lsig, char* sig, int nb){
   return general(2, id, lmess, mess, lsig, sig, NULL, -1, NULL, -1, -1, nb);
}

message demandeConnexion(){
    return general(3, -1, -1, NULL, -1, NULL, NULL, -1, NULL, -1, -1, -1);
}

message envoieInfo(int id, char *ip , int port){
    return general(4, id, -1, NULL, -1, NULL, ip, port, NULL, -1, -1, -1);
}

message demandeID(int id, char *ip , int port, char* cle){
    return general(5, id, -1, NULL, -1, NULL, ip, port, cle, -1, -1, -1);
}

message acceptID(){
    return general(50, -1, -1, NULL, -1, NULL, NULL, -1, NULL, -1, -1, -1);
}

message refuseID(int id){
    return general(51, id, -1, NULL, -1, NULL, NULL, -1, NULL, -1, -1, -1);
}

message demandeInfo(int id, char *ip , int port, char* cle){
    return general(6, id, -1, NULL, -1, NULL, ip, port, cle, -1, -1, -1);
}

message code7(int id, char *ip , int port, int nb){
    return general(7, id, -1, NULL, -1, NULL, ip, port, NULL, -1, -1, nb);
}

message initialiseVente(int id, int numv, int prix){
    return general(8, id, -1, NULL, -1, NULL, NULL, -1, NULL, numv, prix, -1);
}

message encherie(int id, int numv, int prix){
    return general(9, id, -1, NULL, -1, NULL, NULL, -1, NULL, numv, prix, -1);
}

message code11(int id, int numv, int prix){
    return general(11, id, -1, NULL, -1, NULL, NULL, -1, NULL, numv, prix, -1);
}

message code12(int id, int numv, int prix){
    return general(12, id, -1, NULL, -1, NULL, NULL, -1, NULL, numv, prix, -1);
}

message quitter(int id){
    return general(13, id, -1, NULL, -1, NULL, NULL, -1, NULL, -1, -1, -1);
}

message rejetEnchereConcurence(int id, int numv, int prix){
    return general(14, id, -1, NULL, -1, NULL, NULL, -1, NULL, numv, prix, -1);
}

message rejetEnchereAutre(int id, int numv, int prix){
    return general(15, id, -1, NULL, -1, NULL, NULL, -1, NULL, numv, prix, -1);
}

message disparitionSuperviseur(int id, int numv){
    return general(16, id, -1, NULL, -1, NULL, NULL, -1, NULL, numv, -1, -1);
}

message annuleDisparitionSuperviseur(int id, int numv){
    return general(17, id, -1, NULL, -1, NULL, NULL, -1, NULL, numv, -1, -1);
}

message disparitionPair(int id, int nb){
    return general(18, id, -1, NULL, -1, NULL, NULL, -1, NULL, -1, -1, nb);
}
