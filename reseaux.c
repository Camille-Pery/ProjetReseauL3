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

struct sockaddr_in6 adrso_encheres;
struct sockaddr_in6 adrso_perso;
struct sockaddr_in6 adrso_liaison;

int sock_udp; // socket pour la communication perso en UDP
int sock_tcp; // socket pour la communication perso en TCP

fd_set a_surveiller;
int maxfd;

void init_perso(){

   // Initialisation de l'adresse perso
    struct sockaddr_in6 adrso_perso;
    memset(&adrso_perso, 0, sizeof(adrso_perso));
    adrso_perso.sin6_family = AF_INET6;
    adrso_perso.sin6_addr = in6addr_any;
    adrso_perso.sin6_port = htons(port_perso);

    // Renseignement de l'adresse perso
    inet_ntop(AF_INET6, &(adrso_perso.sin6_addr), adr_perso, sizeof(adr_perso));

    // Initialisation de la socket pour la communication en mode UDP
    sock_udp = socket(AF_INET6, SOCK_DGRAM, 0);
    if(sock_udp < 0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (bind(sock_udp, (struct sockaddr *)&adrso_perso, sizeof(adrso_perso)) < 0){
      perror("bind");
      exit(EXIT_FAILURE);
    }

    // Initialisation de la socket pour la communication en mode TCP
    sock_tcp = socket(AF_INET6, SOCK_STREAM, 0);
    if(sock_tcp < 0){
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (bind(sock_tcp, (struct sockaddr *)&adrso_perso, sizeof(adrso_perso)) < 0){
      perror("bind");
      exit(EXIT_FAILURE);
    }

    // Initialisation de l'ensemble des sockets à surveiller pour la réception de messages en mode TCP
    FD_ZERO(&a_surveiller);
    FD_SET(sock_tcp, &a_surveiller);
    maxfd = sock_tcp;

    if(listen(sock_tcp, 0)<0){
        perror("listen");
        exit(EXIT_FAILURE);
    }
}

void init_liaison(char* adr_liaison, uint16_t port_liaison){

    // Remplissage de la socket de liaison
    memset(&adrso_liaison, 0, sizeof(adrso_liaison));
    adrso_liaison.sin6_family = AF_INET6;
    adrso_liaison.sin6_port = htons(port_liaison);
    inet_pton(AF_INET6, adr_liaison, &adrso_liaison.sin6_addr);

    /*
    // Abonnement au groupe multicast de liaison
    struct ipv6_mreq group;
    memset(&group, 0, sizeof(group));
    inet_pton (AF_INET6, adr_liaison, &group.ipv6mr_multiaddr);
    if(setsockopt(sock_udp, IPPROTO_IPV6, IPV6_JOIN_GROUP, &group, sizeof(group))<0){
        perror("erreur abonnement groupe");
        exit(EXIT_FAILURE);
    }*/

    /*On lance la connexion au serveur de liaison en parraléle*/
    /*pthread_t thread;
    if (pthread_create(&thread, NULL, connexion, NULL)){
        perror("pthread_create");
        }*/
}

void init_encheres(char adr_encheres[INET6_ADDRSTRLEN], uint16_t port_encheres){

    // Remplissage de la socket d'enchères
    memset(&adrso_encheres, 0, sizeof(adrso_encheres));
    adrso_encheres.sin6_family = AF_INET6;
    adrso_encheres.sin6_port = htons(port_encheres);
    inet_pton(AF_INET6, adr_encheres, &adrso_encheres.sin6_addr);

    // Abonnement au groupe multicast d'enchères
    struct ipv6_mreq group;
    memset(&group, 0, sizeof(group));
    inet_pton (AF_INET6, adr_encheres, &group.ipv6mr_multiaddr);
    if(setsockopt(sock_udp, IPPROTO_IPV6, IPV6_JOIN_GROUP, &group, sizeof(group))<0){
        perror("erreur abonnement groupe");
        exit(EXIT_FAILURE);
    }
}

int diffusion(struct sockaddr_in6* adr_dest, message mess){
    int len;
    uint8_t* buf = messagetoSend(mess, &len);
    int s = sendto(sock_udp, buf, len, 0, (struct sockaddr*)adr_dest, sizeof(adr_dest));
    if (s < 0) perror("send");
    free(buf);
    return s;
}

int diffusion_encheres(message mess){
    return diffusion(&adrso_encheres, mess);
}

int diffusion_liaison(message mess){
    return diffusion(&adrso_liaison, mess);
}


int envoi_tcp(struct sockaddr_in6 *adrso, message mess){
    // Mise en place de la socket
    int sock = socket(PF_INET6, SOCK_STREAM, 0);
    if(sock == -1){
        perror("creation socket");
        exit(EXIT_FAILURE);
    }
    if(connect(sock, (struct sockaddr *)adrso, sizeof(struct sockaddr_in6))==-1){
        perror("echec de la connexion");
        exit(EXIT_FAILURE);
    }

    // Envoi du message
    int len;
    uint8_t* buf = messagetoSend(mess, &len);
    int ecrits = 0;
    while(ecrits < len){
        int r = send(sock, buf, len-ecrits,0);
        if(r < 0){
            perror("send");
            exit(EXIT_FAILURE);
        }
        ecrits += r;
    }
    free(buf);

    // Fermeture de la socket
    close(sock);

    return 0;
}

int envoi_tcp_par_id(uint16_t id, message mess){

    // Adresse de destination
    struct sockaddr_in6 adrso;
    if(get_pair_adr(id, &adrso)==-1) return -1; // pair non trouvé

    return envoi_tcp(&adrso, mess);
}

int reception_tcp(message* mess){
    fd_set activite = a_surveiller;
    if(select(maxfd+1, &activite, NULL, NULL, NULL) < 0){
        perror("select");
        exit(EXIT_FAILURE);
    }

    for(int sockfd=0; sockfd <= maxfd; sockfd++){
        if(FD_ISSET(sockfd, &activite)){
            if(sockfd == sock_tcp){ // Un nouveau client tente de se connecter
                int newsock = accept(sock_tcp, NULL, NULL);
                if(newsock < 0){
                    perror("accept");
                    return -1;
                } else {
                    FD_SET(newsock, &a_surveiller);
                    if (newsock > maxfd) maxfd = newsock;
                    reception_tcp(mess);
                }
            } else {
                // Reception d'un message que l'on suppose de taille 146 (à réécrire plus tard pour s'adapter à la taille du message...)
                uint8_t bufferrec[MAXLENGTH];
                int a_lire = 146;
                int lus = 0;
                while(lus < a_lire){
                    int r = recv(sockfd, bufferrec, a_lire-lus, 0);
                    if(r < 0){
                        perror("recv");
                        exit(EXIT_FAILURE);
                    }
                    lus += r;
                }
                *mess = messageFromBytes(bufferrec);
                return 0;
            }
        }
    }
    return 0;
}

int envoi_udp(struct sockaddr_in6* adr_dest, message mess){
    int len;
    uint8_t* buf = messagetoSend(mess, &len);
    int env = sendto(sock_udp, buf, len, 0, (struct sockaddr*)adr_dest, sizeof(struct sockaddr_in6));
    if(env < 0) perror("sendto");
    free(buf);
    return env;
}

int envoi_udp_par_id(uint16_t id, message mess){
    // Adresse de destination
    struct sockaddr_in6 adrso;
    if(get_pair_adr(id, &adrso)==-1) return -1; // pair non trouvé

    // Envoi du message
    return envoi_udp(&adrso, mess);
}

int reception_udp_timeout(message* mess, int t, struct sockaddr_in6* adr_src){
    struct timeval timeout;
    timeout.tv_sec=t;
    timeout.tv_usec=0;

    //initialisation du pointeur sur les descripteur en lecture

    fd_set readfds;
    FD_ZERO(&readfds);        // Vide l'ensemble
    FD_SET(sock_udp, &readfds);   // Ajoute la socket qu'on veut surveiller

    int ret =select(sock_udp+1,&readfds,NULL,NULL,&timeout); // regarde si ya un message pour eviter de faire un read bloquant

    if(ret>0) reception_udp(mess, adr_src);
    return ret;
}

int reception_udp(message* mess, struct sockaddr_in6* adr_src){
    uint8_t buf[MAXLENGTH];
    socklen_t lensock = sizeof(struct sockaddr_in6);
    int rec = recvfrom(sock_udp, buf, sizeof(buf), 0, (struct sockaddr*)adr_src, &lensock);
    if(rec < 0){
        perror("recv");
        return -1;
    }
    *mess = messageFromBytes(buf);
    return 0;
}
