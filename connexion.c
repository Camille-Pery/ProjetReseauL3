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
#include "creationMessage.h"
#include "pairs.h"
#include "ventes.h"
#include "reseaux.h"
#include <stdbool.h> 


#define ADR_LIAISON "::1"
#define PORT_LIAISON 2525
#define T2 1 // modification temporaire de T2 afin de faciliter les tests

char adr_encheres[INET6_ADDRSTRLEN];
uint16_t port_encheres;

int attente_Message_Liaison(bool estHote,int sock,struct sockaddr_in6 adr_client);
int recupere_information_Connexion();

message checkId(message mess){
    if (isIdAvailable(mess.ID)){
        return acceptID();
    }else{
        int id=nouvel_id();
        return refuseID(id);
    }
}

int createSystemEnchere(struct sockaddr_in6 adr_client) {
    // Préparer l'adresse locale pour bind (pour recevoir en tant qu'hôte)
    int sock = socket(PF_INET6,SOCK_DGRAM,0);
    struct sockaddr_in6 adr_local;
    memset(&adr_local, 0, sizeof(adr_local));
    adr_local.sin6_family = AF_INET6;
    adr_local.sin6_port = htons(PORT_LIAISON);
    adr_local.sin6_addr = in6addr_any;
    adr_local.sin6_scope_id = 0;

    if (bind(sock, (struct sockaddr *)&adr_local, sizeof(adr_local)) < 0) {
        perror("bind");
        return -1;
    }

    printf("Je suis devenu hôte. En attente d’un message...\n");
    port_encheres=1234;
    strcpy( adr_encheres,"::2");
    attente_Message_Liaison(true,sock,adr_client);
    return 0;
}


message prepareReponse (message recu){
    switch (recu.CODE){
        //si on reçoit une nouvelle connexion on envoie ses infos
        case 3:
        return envoieInfo(id_perso, adr_perso, port_perso);

        case 5:
        message mess=checkId(recu);
        printf("yeah %d\n",recu.ID);
        return mess;

        case 6:
        ajouter_pair(recu.ID, recu.IP,recu.PORT, recu.CLE);
        return initialiseMessage();

        default:
        printf("Pas encore implémenter\n");
        return initialiseMessage();
    }
    return initialiseMessage();

}

int attente_Message_Liaison(bool estHote,int sock,struct sockaddr_in6 adr_client){
    while(1){
         // Préparer les buffers pour recevoir et envoyer
    u_int8_t bufferrec[MAXLENGTH];
    socklen_t lensock = sizeof(adr_client);

    // Attente de message entrant
    ssize_t rec = recvfrom(sock, bufferrec, MAXLENGTH - 1, 0,
                           (struct sockaddr *)&adr_client, &lensock);
    if (rec < 0) {
        perror("recvfrom");
        return -1;
    }

    message recu=messageFromBytes(bufferrec);
    printMessage(recu);
    message reponse = prepareReponse(recu); 

    if(reponse.CODE!=0){
        // Réponse au client

        printMessage(reponse);
        int len;
        u_int8_t *buffer=messagetoSend(reponse, &len);
        int s = sendto(sock,buffer,len,0,(struct sockaddr *) &adr_client,lensock);
        if (s < 0) {
            perror("sendto");
            return -1;
        }
        free(buffer);
        printf("Réponse envoyée au client.\n");
    }
    freeMessage(recu);
    freeMessage(reponse);
    }
}

void connexion(){

    //init_liaison(ADR_LIAISON, PORT_LIAISON);

    int sock = socket(PF_INET6,SOCK_DGRAM,0);
    if (sock<0) return ;

    //adresse de destination
    struct sockaddr_in6 adrso_liaison;
    memset(&adrso_liaison,0,sizeof(adrso_liaison));
    adrso_liaison.sin6_family=AF_INET6;
    inet_pton(AF_INET6, ADR_LIAISON, &adrso_liaison.sin6_addr);
    adrso_liaison.sin6_port = htons(PORT_LIAISON);
    socklen_t lensock = sizeof(adrso_liaison);

    //Demande de connexion
    message demandeCo = demandeConnexion();
    printMessage(demandeCo);
    int len;
    u_int8_t *buffer=messagetoSend(demandeCo, &len);

    message mess4; // réponse d'un pair

    // on tente 3 fois de se connecter
    for (int i=0;i<3;i++){
        int env=sendto(sock,buffer,len,0,(struct sockaddr *) &adrso_liaison,lensock);
        if (env < 0) {
            perror("echec sendto");
            close(sock);
            return;
        }

        //temps d'attente pour la reception

        struct timeval timeout;
        timeout.tv_sec=T2;
        timeout.tv_usec=0;

        //initialisation du pointeur sur les descripteur en lecture

        fd_set readfds;
        FD_ZERO(&readfds);        // Vide l'ensemble
        FD_SET(sock, &readfds);   // Ajoute la socket qu'on veut surveiller


        int ret =select(sock+1,&readfds,NULL,NULL,&timeout); // regarde si ya un message pour eviter de faire un read bloquant

        if (ret<0){
            perror("select");
        }
        if(ret==0){
        printf("Je n'ai rien reçu\n");
        }else{
            // on recupère grace au code 4 l'id, l'ip et le port des pairs
            uint8_t bufrec[MAXLENGTH];
            ssize_t r = recv(sock, bufrec, MAXLENGTH, 0);
            if(r < 0){
                freeMessage(mess4);
                continue;
            }
            mess4 = messageFromBytes(bufrec);
            //si le message n'est pas un code 4 il ne nous concerne pas et ont continue
            if(mess4.CODE != 4){
                freeMessage(mess4);
                continue;
            }
            else{
                goto connexion;
            }
            
        }
    }
    close(sock);
    createSystemEnchere(adrso_liaison);

    connexion:

    if (recupere_information_Connexion(mess4)==1){
        freeMessage(mess4);
        return;
    }
    freeMessage(mess4);
    attente_Message_Liaison(false,sock,adrso_liaison);
    return;
}

int ajoutePairCode7(message mess){
    printMessage(mess);
    if (mess.CODE!=7){
        return 1;
    }
    strcpy(adr_encheres,mess.IP);
    port_encheres=mess.PORT;
    for (int i=0;i<mess.NB;i++){
        ajouter_pair(mess.INFO[i].ID,mess.INFO[i].IP,mess.INFO[i].PORT,mess.INFO[i].CLE);
    }

    return 0;
}

int recupere_information_Connexion(message mess4){
    // Préparation de l'adresse d'un pair ayant répondu
   
    int sock;
    struct sockaddr_in6 server_addr;

    // Création de la socket
    sock = socket(AF_INET6, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Configuration de l'adresse du serveur
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin6_family = AF_INET6;
    server_addr.sin6_port = htons(mess4.PORT);

    // Convertir l'adresse IPv6 texte -> binaire
    if (inet_pton(AF_INET6, mess4.IP, &server_addr.sin6_addr) <= 0) {
        perror("inet_pton");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Connexion au serveur
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect 2");
        close(sock);
        exit(EXIT_FAILURE);
    }

    printf("Connecté au serveur [%s]:%d\n", mess4.IP, mess4.PORT);

    message mess5=demandeID(id_perso,adr_perso,port_perso,cle_perso);

    printMessage(mess5);
        int len;
        u_int8_t *buffer=messagetoSend(mess5, &len);
        if (send(sock, buffer, len, 0) < 0) {
            perror("send");
        }

        int rec= recv(sock, buffer, MAXLENGTH- 1, 0);
        if (rec < 0) {
            perror("recv");
            return 1;
        }

    message recu=messageFromBytes(buffer);

    if (recu.CODE==51){
        id_perso=recu.ID;
    }else{
        if(recu.CODE!=50){
            perror("Probléme de code lors de la réception de la demande d'id");
            return 1;
        }
    }
    freeMessage(recu);
    u_int8_t bufferRep[MAXLENGTH];
    rec= recv(sock, bufferRep, MAXLENGTH-1, 0);
    if (rec < 0) {
        perror("recv");
        return 1;
    }
    printf("\n\nmessage7 %d\n\n",rec);
    message informationPair=messageFromBytes(bufferRep);
    printMessage(informationPair);
    if(ajoutePairCode7(informationPair)==1){
        freeMessage(informationPair);
        return 1;
    }
    freeMessage(informationPair);
    close(sock);
    return 0;
}

//transmition des informations sur le nouveau Pair

int transmetNouveauPair(int id,char* ip,int port,char* cle){

    message info =demandeInfo(id,ip ,port,cle);
    int len;
    u_int8_t *bufferRep=messagetoSend(info, &len);

    liste_pairs* actual=pairs;
    //on regarde pour chaque pair connue s'il à le même id que l'id envoyé
    while(actual !=NULL){
    int sock;
    struct sockaddr_in6 server_addr;

    // Création de la socket
    sock = socket(AF_INET6, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Configuration de l'adresse du serveur
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin6_family = AF_INET6;
    server_addr.sin6_port = htons(actual->p.port);

    // Convertir l'adresse IPv6 texte -> binaire
    if (inet_pton(AF_INET6,actual->p.adr, &server_addr.sin6_addr) <= 0) {
        perror("inet_pton");
        close(sock);
        exit(EXIT_FAILURE);
    }

    // Connexion au serveur
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sock);
        exit(EXIT_FAILURE);
    }

    //envoie des infoss
    if (send(sock, bufferRep, len, 0) < 0) {
        perror("send");
    }
    
    close(sock);

    actual=actual->suivant;
    }

    freeMessage(info);
    //on oublie pas d'ajouter le pair à soi même
    ajouter_pair(id, ip,port, cle);
    return 0;
}

message recupereInformationPair(){
    message mess=code7(id_perso,adr_encheres,port_encheres,0);

    liste_pairs* actual=pairs;
    //on regarde pour chaque pair* et on ajoute ces info
    while(actual !=NULL){
        addInfo(&mess,actual->p.id,actual->p.adr,actual->p.port,actual->p.cle_pub);
        printf("actual -> p.id %d\n", actual->p.id);
        actual=actual->suivant;
    }
    //on ajoutes ses propres informations
    addInfo(&mess,id_perso,adr_perso,port_perso,cle_perso);
    return mess;
}


//reception des messages sur l'adresse perso
void surveille_adress_perso(){
    // Initialisation de la socket perso pour la communication en mode TCP
    int sock_perso_tcp = socket(AF_INET6, SOCK_STREAM, 0);
    if(sock_perso_tcp < 0){
        perror("socket");
        exit(EXIT_FAILURE);
    }
// Initialisation de l'adresse perso

    struct sockaddr_in6 adrso_perso;
    memset(&adrso_perso, 0, sizeof(adrso_perso));
    adrso_perso.sin6_family = AF_INET6;
    adrso_perso.sin6_addr = in6addr_any;
    adrso_perso.sin6_port = htons(port_perso);

    // Renseignement de l'adresse perso
    inet_ntop(AF_INET6, &(adrso_perso.sin6_addr), adr_perso, sizeof(adr_perso));

    // Liaison (bind)
    if (bind(sock_perso_tcp, (struct sockaddr *)&adrso_perso, sizeof(adrso_perso)) < 0) {
        perror("bind");
        close(sock_perso_tcp);
        exit(EXIT_FAILURE);
    }
    printf("serveur initialiser");
    int r = listen(sock_perso_tcp, 2);
        if (r < 0) {
        perror("erreur listen");
        exit(2);
        }
    while(1){
        //attende de connexion d'un pair
        printf("En attente d’un nouveau client...\n");
        int client_sock = accept(sock_perso_tcp, NULL, NULL);
        if (client_sock < 0) {
            perror("accept");
            close(sock_perso_tcp);
            exit(EXIT_FAILURE);
        }
        //action
        u_int8_t buffer[MAXLENGTH];

        while(1){

        // Attente de message entrant
        int rec= recv(client_sock, buffer, MAXLENGTH - 1, 0);
        if (rec < 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        //cas de fin de connexion
        if(rec==0){
            break;
        }

        message recu=messageFromBytes(buffer);
        printf("message reçu\n");
        message reponse = prepareReponse(recu);
        if (reponse.CODE!=0){
        int len;
        u_int8_t *bufferRep=messagetoSend(reponse, &len);
        if (send(client_sock, bufferRep, len, 0) < 0) {
            perror("send");
        }
        if (reponse.CODE==50 || reponse.CODE ==51){
            int id_nouveau_pair = recu.ID;
            if(reponse.CODE == 51){
                id_nouveau_pair = reponse.ID;
            }
            message informationPair=recupereInformationPair();
            printMessage(informationPair);
            u_int8_t *bufferPair=messagetoSend(informationPair, &len);
            printf("%d\n",len);
            if (send(client_sock,bufferPair, len, 0) < 0) {
                perror("send");
            }
            freeMessage(informationPair);
            transmetNouveauPair(id_nouveau_pair,recu.IP,recu.PORT,recu.CLE);
            printf("Reponse.ID %d\n", reponse.ID);
        }
        }
        freeMessage(reponse);
        freeMessage(recu);
    }
    printf("finit parler avec client\n");
    close(client_sock);
    }
}
