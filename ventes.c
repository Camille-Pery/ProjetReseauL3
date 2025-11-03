#include <stdint.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include "ventes.h"
#include "pairs.h"

typedef struct {
    uint32_t numv; // numéro de la vente
    uint32_t prix; // dernier prix validé (ou prix initial à défaut)
    uint16_t superviseur; // identifiant du superviseur
    uint16_t gagnant; // identifiant du gagnant s'il y en a un, du superviseur sinon
    int status; // indique si la vente a été finalisée
} vente;

typedef struct liste_ventes {
    vente v;
    struct liste_ventes* suivant;
} liste_ventes;

liste_ventes* ventes_en_cours = NULL;
liste_ventes* ventes_finalisees = NULL;
liste_ventes* ventes_perso_en_cours = NULL;
liste_ventes* ventes_perso_finalisees = NULL;

int cpt = 0; // nombre de ventes initialisées par le pair

int ajouter_vente_aux(liste_ventes* lst, vente v){
    liste_ventes* lst2 = (liste_ventes*)malloc(sizeof(liste_ventes));
    lst2->v = v;
    lst2->suivant = lst;
    lst = lst2;
    return 0;
}

int ajouter_vente(uint32_t numv, uint32_t prix, uint16_t superviseur){
    vente v;
    v.numv = numv;
    v.prix = prix;
    v.superviseur = superviseur;
    v.gagnant = superviseur;
    v.status = 0;
    ajouter_vente_aux(ventes_en_cours, v);
    return 0;
}

uint32_t initier_vente(uint32_t prix){
    vente v;
    v.numv = (id_perso << 16) | (++cpt);
    v.prix = prix;
    v.superviseur = id_perso;
    v.gagnant = id_perso;
    v.status = 0;
    ajouter_vente_aux(ventes_perso_en_cours, v);
    return ventes_perso_en_cours->v.numv;
}

int suppr_vente(liste_ventes *lst, uint32_t numv){
    if(lst == NULL) return -1; // pair non trouvé
    if(lst->v.numv == numv){
        liste_ventes* s = lst->suivant;
        free(lst);
        lst = s;
        return 0;
    }
    for(liste_ventes* l = lst; l->suivant != NULL; l = l->suivant){
        if(l->suivant->v.numv == numv){
            liste_ventes* s = l->suivant->suivant;
            free(l->suivant);
            l->suivant = s;
            return 0;
        }
    }
    return -1; // pair non trouvé
}

void free_lst(liste_ventes* lst){
    while(lst != NULL) suppr_vente(lst, lst->v.numv);
}

void free_ventes(){
    free_lst(ventes_en_cours);
    free_lst(ventes_perso_en_cours);
    free_lst(ventes_finalisees);
    free_lst(ventes_perso_finalisees);
}
