#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "playList.h"
#include "ihm.h"
#include "morceau.h"

void afficherPlaylist(t_playlist *pPlaylists){
    printf("Playlist %s\t%d\n",pPlaylists->pNom, pPlaylists->nbMorceaux);
    for( int i = 0; i< pPlaylists->nbMorceaux; i++){
        t_morceau *pMorceau = pPlaylists->ppMorceaux[i];
        printf("%s\t%d\n", pMorceau->pTitre, pMorceau->nbReference);
    }
    printf("\n");
}