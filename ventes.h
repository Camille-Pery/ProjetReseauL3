#ifndef VENTES_H
#define VENTES_H

#include <arpa/inet.h>
#include <netinet/in.h>

int ajouter_vente(uint32_t numv, uint32_t prix, uint16_t superviseur);
uint32_t initier_vente(uint32_t prix); // renvoie le numéro de la vente initiée
void free_ventes(); // pour quand on quitte le système

#endif
