#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "playList.h"
#include "ihm.h"
#include "morceau.h"

void initMorceau(t_morceau *pMorceau, char *pTitre, char *pInterpretre, int annee, int duree_titre){
    pMorceau->nbReference = 0;
    
/*    int taille_titre = strlen(pTitre);
    pMorceau->pTitre = realloc(pTitre, taille_titre+1);
*/
    pMorceau->pTitre = strdup(pTitre);
/*
    int taille_interpret = strlen(pInterpretre);
    pMorceau->pInterpretre = realloc(pInterpretre, taille_interpret+1);
*/
    pMorceau->pInterpretre = strdup(pInterpretre);

    pMorceau->annee = annee;
    pMorceau->duree_titre=duree_titre;
}
//ajouter un morceau
void ajouterMorceau(t_playlist *pPlaylists, t_morceau *pMorceau){
    if(pPlaylists->nbMorceaux+1 > pPlaylists->capacite){
        redimensionnerPlaylist(pPlaylists,pPlaylists->nbMorceaux+1);
    }
//    initMorceau(pPlaylists->ppMorceaux[pPlaylists->nbMorceaux],pMorceau->pTitre,pMorceau->pInterpretre,pMorceau->annee,pMorceau->duree_titre);
    pPlaylists->ppMorceaux[pPlaylists->nbMorceaux] = pMorceau;
    pPlaylists->ppMorceaux[pPlaylists->nbMorceaux]->nbReference++;

    pPlaylists->nbMorceaux++;

}

void suppMorceau(t_playlist *pPlaylists, char *pTitre){
    for(int i = 0; i < pPlaylists->nbMorceaux; i++){
        t_morceau *pmorceau = pPlaylists->ppMorceaux[i];

        if(strcmp(pmorceau->pTitre, pTitre)== 0){
            printf("suppMorceau : %s\t%d\n", pmorceau->pTitre, pmorceau->nbReference);

            pmorceau->nbReference--;
            if(pmorceau->nbReference==0){
                free(pmorceau->pInterpretre);
                free(pmorceau->pTitre);
                free(pmorceau);
            }
//            memmove(pmorceau, pmorceau+1, (pPlaylists->nbMorceaux-(i+1))*sizeof(t_morceau*));
            memmove(&pPlaylists->ppMorceaux[i], &pPlaylists->ppMorceaux[i+1], (pPlaylists->nbMorceaux-(i+1))*sizeof(t_morceau *));
            pPlaylists->nbMorceaux--;
            break;
        }
    }

}
t_morceau *creeMorceau(char *pTitre, char *pInterpretre, int annee, int duree_titre){
    t_morceau *pMorceau = malloc(sizeof(t_morceau));
    initMorceau(pMorceau, pTitre, pInterpretre,annee,duree_titre);
    return pMorceau;
}