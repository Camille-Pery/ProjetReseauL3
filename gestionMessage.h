#ifndef GESTION_MESSAGE_H
#define GESTION_MESSAGE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <arpa/inet.h>
#include <string.h>

#define MAXLENGTH 1000000 //à modifier
#define MAX_UTILISATEUR 100

typedef struct messageSend {
    uint8_t CODE;
    uint8_t ID[2];
    uint8_t LMESS;
    uint8_t *MESS;
    uint8_t LSIG;
    uint8_t *SIG;
    uint8_t IP[16];
    uint8_t PORT[2];
    uint8_t CLE[113];
    uint8_t NUMV[4];
    uint8_t PRIX[4];
    uint8_t NB[2];

}messageSend;

typedef struct info{
    int ID;
    char *IP;
    int PORT;
    char *CLE;
} info;

typedef struct message{
    int CODE;
    int ID;
    int LMESS;
    char* MESS;
    int LSIG;
    char* SIG;
    char* IP;
    int PORT;
    char* CLE;
    int NUMV;
    int PRIX;
    int NB;
    info INFO[MAX_UTILISATEUR];
}message;


message initialiseMessage();
int freeMessage (message message);
message messageFromBytes(uint8_t *send);
u_int8_t *messagetoSend(message mess, int* len);
void printMessage(message mess);
int getLengthMessage(message mess);
void addInfo (message *mess,int id,char *ip,int port,char*cle);

#endif
