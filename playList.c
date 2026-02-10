#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "playList.h"
#include "ihm.h"
#include "morceau.h"

void redimensionnerPlaylist(t_playlist *pPlaylist, int nvCapacite) {
    if(nvCapacite < pPlaylist->nbMorceaux){
        perror("Erreur de nvCapacite");
    }
    t_morceau **ppMorceaux = (t_morceau **)realloc(pPlaylist->ppMorceaux, nvCapacite*sizeof(t_morceau*));
    pPlaylist->ppMorceaux = ppMorceaux;
    pPlaylist->capacite = nvCapacite;
}
void initPlaylist(t_playlist *pPlaylists, char *pNom, int capacite){
//    printf("TEST 1\n");
    //int taille_nom = strlen(pNom);
    //pPlaylists->pNom = realloc(pNom, taille_nom+1);
    pPlaylists->pNom = strdup(pNom);
//    printf("TEST 1.1\n");

    pPlaylists->capacite = capacite;
    pPlaylists->nbMorceaux = 0;
    pPlaylists->ppMorceaux= calloc(capacite, sizeof(t_morceau*));
//    printf("TEST 2 %s \n", pPlaylists->pNom);
}

void ajouterPlaylist(t_playlist *pPlaylists, char* pNom, int capacite){
    t_playlist *tmp = realloc(pPlaylists,(nbPlaylist+1)*sizeof(t_playlist));
    nbPlaylist++;
    pPlaylists = tmp;
    initPlaylist(&(pPlaylists[nbPlaylist-1]), pNom, 3);
    
}

void suppPlaylist(t_playlist *pPlaylists,char *nom){
    for( int i = 0; i< nbPlaylist; i++){
        if(strcmp(pPlaylists[i].pNom, nom)==0){
            printf("supp playlist : %s\n",pPlaylists[i].pNom);
            //for(int j = 0; j < pPlaylists[i].nbMorceaux; j++){
            //    suppMorceau(&(pPlaylists[i]), pPlaylists[i].ppMorceaux[j]->pTitre);
            //}
            while (pPlaylists[i].nbMorceaux > 0) {
                suppMorceau(&(pPlaylists[i]), pPlaylists[i].ppMorceaux[0]->pTitre);
            }
            memmove(&pPlaylists[i], &pPlaylists[i+1], (nbPlaylist-(i+1))*sizeof(t_playlist));
            nbPlaylist--;        
            break;
        }
    }
}