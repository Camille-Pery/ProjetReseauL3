#include <unistd.h>
#include <stdbool.h> 
#include "pairs.h"
#include "gestionMessage.h"

void freeInfo(info info);


message messageFromBytes(uint8_t *send) {
    message mess = initialiseMessage();
    int index = 0;

    // CODE
    mess.CODE = send[index++];
    
    // ID
    mess.ID = (send[index] << 8) | send[index + 1];
    index += 2;

    // LMESS
    mess.LMESS = send[index++];

    // MESS
    if (mess.LMESS > 0) {
        char *message = malloc(mess.LMESS + 1);
        strncpy(message, (char*)&send[index], mess.LMESS);
        message[mess.LMESS] = '\0';
        mess.MESS = message;
        index += mess.LMESS;
    }

    // LSIG
    mess.LSIG = send[index++];

    // SIG
    if (mess.LSIG > 0) {
        char *sig = malloc(mess.LSIG + 1);
        strncpy(sig, (char*)&send[index], mess.LSIG);
        sig[mess.LSIG] = '\0';
        mess.SIG = sig;
        index += mess.LSIG;
    }

    // IP
    strncpy(mess.IP, (char*)&send[index], 16);
    index += 16;

    // PORT
    mess.PORT = (send[index] << 8) | send[index + 1];
    index += 2;

    // CLE
    strncpy(mess.CLE, (char*)&send[index], 113);
    index += 113;

    // NUMV
    mess.NUMV = (send[index] << 24) | (send[index + 1] << 16) | (send[index + 2] << 8) | send[index + 3];
    index += 4;

    // PRIX
    mess.PRIX = (send[index] << 24) | (send[index + 1] << 16) | (send[index + 2] << 8) | send[index + 3];
    index += 4;

    // NB
    mess.NB = (send[index] << 8) | send[index + 1];
    index += 2;

    //mess.INFO = malloc(mess.NB * sizeof(info));

    for (int i = 0; i < mess.NB; i++) {
        info info;

        // ID
        info.ID = (send[index] << 8) | send[index + 1];
        index += 2;

        char *ip = malloc(17);  // 16 + \0
        strncpy(ip, (char*)&send[index], 16);
        ip[16] = '\0';
        info.IP = ip;
        index += 16;

        info.PORT = (send[index] << 8) | send[index + 1];
        index += 2;

        
        char *cle = malloc(114);  // 113 + \0
        strncpy(cle, (char*)&send[index], 113);
        cle[113] = '\0';
        info.CLE = cle;
        index += 113;

        mess.INFO[i] = info;
    }

    return mess;
}


/*message messageFromBytes(uint8_t *send) {
    message mess=initialiseMessage();
    int index = 0;

    // CODE
    mess.CODE = (int)send[index];
    index++;

    // ID
    mess.ID = (send[index] << 8) | send[index + 1];
    index += 2;

    // LMESS
    mess.LMESS = (int)send[index];
    index++;

    // MESS

    if(mess.LMESS>0){
    char *message=malloc(sizeof(char)*(mess.LMESS+1));
    strncpy(message, (char*)&send[index], mess.LMESS);
    message[mess.LMESS]='\0';
    mess.MESS=message;
    index += mess.LMESS;
    }

    // LSIG
    mess.LSIG = (int)send[index];
    index++;

    // SIG
    if(mess.LSIG>0){
        char *sig=malloc(sizeof(char)*(mess.LSIG+1));
        strncpy(sig, (char*)&send[index], mess.LSIG);
        sig[mess.LSIG]='\0';
        mess.SIG=sig;
        index += mess.LSIG;
        }

    // IP
    strncpy(mess.IP, (char*)&send[index], 16);   
    index += 16;

    // PORT
    mess.PORT = (send[index] << 8) | send[index + 1];
    index += 2;

    // CLE
    strncpy(mess.CLE, (char*)&send[index], 113);   
    index += 113;

    // NUMV
    mess.NUMV = (send[index] << 24) | (send[index + 1] << 16) | (send[index + 2] << 8) | send[index + 3];
    index += 4;

    // PRIX
    mess.PRIX = (send[index] << 24) | (send[index + 1] << 16) | (send[index + 2] << 8) | send[index + 3];
    index += 4;

    // NB
    mess.NB = (send[index] << 8) | send[index + 1];
    index += 2;

    for(int i=0;i<mess.NB;i++){
        info info;
        
        info.ID= (send[index] << 8) | send[index + 1];
        index += 2;
        
        char* ip=malloc(sizeof(char)*16); //taille max d'une ip (ajouté +1 pour \0 ? )
        memset(ip,0,16);
        strncpy(ip, (char*)&send[index], 16);   
        info.IP=ip;
        index += 16;

        info.PORT= (send[index] << 8) | send[index + 1];
        index += 2;
        
        char* cle=malloc(sizeof(char)*113);
        memset(cle,0,113);
        strncpy(cle, (char*)&send[index], 113);   
        index += 113;
        info.CLE = cle;

        mess.INFO[i]=info;
    }

    return mess;  // Succès
}*/


u_int8_t *messagetoSend(message mess, int* len){
    int longueurMess =getLengthMessage(mess);
    *len = longueurMess;
    u_int8_t *send=malloc(sizeof(uint8_t)*longueurMess);
    //CODE
    send[0]=(uint8_t)mess.CODE;

    //ID
    send[1]=(uint8_t)(mess.ID >> 8);  
    send[2] = (uint8_t)(mess.ID & 0xFF);
    
    //LMESS
    send[3] = (uint8_t)mess.LMESS;
    
    //MESS
    strncpy((char*)send+4, mess.MESS, mess.LMESS);
    
    //LSIG
    send[4+mess.LMESS]=(uint8_t)mess.LSIG;
    
    //SIG
    strncpy((char*)send+5+mess.LMESS, mess.SIG, mess.LSIG);
    int LMESSAGES =mess.LMESS+mess.LSIG;
    
    //IP
    strncpy((char*)send+5+LMESSAGES,mess.IP,16);
    
    //PORT
    send[21+LMESSAGES]=(uint8_t)(mess.PORT >> 8);  
    send[22+LMESSAGES] = (uint8_t)(mess.PORT & 0xFF);

    //CLE
    strncpy((char*)send+23+LMESSAGES,mess.CLE,113);
    
    //NUMV
    send[136+LMESSAGES] = (uint8_t)(mess.NUMV >> 24);  
    send[137+LMESSAGES] = (uint8_t)(mess.NUMV >> 16);  
    send[138+LMESSAGES] = (uint8_t)(mess.NUMV >> 8);  
    send[139+LMESSAGES] = (uint8_t)(mess.NUMV & 0xFF);
    
    //PRIX
    send[140+LMESSAGES] = (uint8_t)(mess.PRIX >> 24);  
    send[141+LMESSAGES] = (uint8_t)(mess.PRIX >> 16);  
    send[142+LMESSAGES] = (uint8_t)(mess.PRIX >> 8);  
    send[143+LMESSAGES] = (uint8_t)(mess.PRIX & 0xFF);
    
    //NB
    send[144+LMESSAGES] = (uint8_t)(mess.NB >> 8);  
    send[145+LMESSAGES] = (uint8_t)(mess.NB & 0xFF);
    LMESSAGES=LMESSAGES+146;
    for(int i=0;i<mess.NB;i++){
         //ID
        send[LMESSAGES]=(uint8_t)(mess.INFO[i].ID >> 8);  
        send[LMESSAGES+1] = (uint8_t)(mess.INFO[i].ID & 0xFF);

        LMESSAGES+=2;

        //IP
        strncpy((char*)send+LMESSAGES,mess.INFO[i].IP,16);
    
        LMESSAGES+=16;

        //PORT
        send[LMESSAGES]=(uint8_t)(mess.INFO[i].PORT >> 8);  
        send[LMESSAGES+1] = (uint8_t)(mess.INFO[i].PORT & 0xFF);

        LMESSAGES+=2;

        //CLE
        strncpy((char*)send+LMESSAGES,mess.INFO[i].CLE,113);

        LMESSAGES+=113;
    }
    return send;
}

message initialiseMessage(){
    message res;
    res.CODE=0;
    res.ID=0;
    res.LMESS=0;
    res.LSIG=0;
    char* ip=malloc(sizeof(char)*16); //taille max d'une ip (ajouté +1 pour \0 ? )
    memset(ip,0,16);
    res.IP=ip;
    res.PORT=0;
    char* cle=malloc(sizeof(char)*113);
    memset(cle,0,113);
    res.CLE = cle;
    res.NUMV=0;
    res.PRIX=0;
    res.NB=0;

    return res;
}


int freeMessage(message mess){
 free(mess.IP);
 free(mess.CLE);
 if (mess.LMESS>0){
    free(mess.MESS);
 }
 if (mess.LSIG>0){
    free(mess.SIG);
 }
 for (int i=0;i<mess.NB;i++){
    freeInfo(mess.INFO[i]);
 }
 return 0;
}

void printInfo(info info){
    printf("L'ID du message est %d\n",info.ID);
    printf("L'IP est %s\n",info.IP);
    printf("Le PORT est %d\n",info.PORT);
    printf("La CLE est %s\n",info.CLE);
}

void printMessage(message mess){
    printf("Le CODE du message est %d\n",mess.CODE);
    printf("L'ID du message est %d\n",mess.ID);
    printf("La LMESS du message est %d\n",mess.LMESS);
    if (mess.LMESS>0){
        printf("Le MESS est %s",mess.MESS);
    }
    printf("La LSIG du message est %d\n",mess.LSIG);
    if (mess.LSIG>0){
        printf("Le SIG est %s\n",mess.SIG);
    }
    printf("L'IP est %s\n",mess.IP);
    printf("Le PORT est %d\n",mess.PORT);
    printf("La CLE est %s\n",mess.CLE);
    printf("Le NUMV est %d\n",mess.NUMV);
    printf("Le PRIX est %d\n",mess.PRIX);
    printf("le NB est %d\n",mess.NB);
    for (int i =0;i<mess.NB;i++){
        printf("\nINFO numéro %d \n",i);
        printInfo(mess.INFO[i]);
    }
}


int getLengthMessage(message mess){
    return 146+mess.LSIG+mess.LMESS+mess.NB*(132);
}
void addInfo (message *mess,int id,char *ip,int port,char*cle){
    // Vérification si le message (mess) et INFO sont valides
    if (mess == NULL || mess->INFO == NULL) {
        // Gérer l'erreur si mess ou INFO est NULL
        return;
    }

    info info;
    
    info.ID=id;
    
    char* stockIp=malloc(sizeof(char)*16); //taille max d'une ip (ajouté +1 pour \0 ? )
    if (stockIp == NULL) {
        // Gérer l'échec de l'allocation mémoire
        return;
    }
    memset(stockIp,0,16);
    // Vérification de l'IP avant d'utiliser strncpy
    if (ip != NULL) {
        strncpy(stockIp, ip, 15); // Copie jusqu'à 15 caractères pour s'assurer qu'il y a de l'espace pour le \0
    } else {
        // Si ip est NULL, gérer l'erreur
        strncpy(stockIp, "127.0.0.1", 15); // Utilisation d'une IP par défaut
    }
    stockIp[15] = '\0';  // Assurer que la chaîne est bien terminée par \0
    info.IP=stockIp;

    info.PORT=port;
    
    char* stockCle=malloc(sizeof(char)*113);
    if (stockCle == NULL) {
        // Gérer l'échec de l'allocation mémoire
        free(stockIp);  // Libérer stockIp si allocation échoue
        return;
    }
    memset(stockCle,0,113);
    // Vérification de la clé avant d'utiliser strncpy
    if (cle != NULL) {
        strncpy(stockCle, cle, 112); // Copie jusqu'à 112 caractères pour éviter le dépassement
    } else {
        // Si cle est NULL, gérer l'erreur
        strncpy(stockCle, "defaultKey", 112); // Utilisation d'une clé par défaut
    }
    stockCle[112] = '\0';  // Assurer que la chaîne est bien terminée par \0

    info.CLE = stockCle;

    // Vérification de la capacité de mess->INFO avant d'ajouter l'info
    if (mess->NB >= MAX_UTILISATEUR) {
        // Gérer l'erreur si le tableau est plein
        free(stockIp);
        free(stockCle);
        return;
    }
    
    mess->INFO[mess->NB]=info;
    mess->NB=mess->NB+1;
}

void freeInfo(info info){
    free(info.IP);
    free(info.CLE);
}
