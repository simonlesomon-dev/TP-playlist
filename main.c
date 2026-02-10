#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "playList.h"
#include "ihm.h"
#include "morceau.h"

int nbPlaylist;
t_playlist *pPlaylists;

int main(){
    pPlaylists = calloc(2,sizeof(*pPlaylists));
    pPlaylists->capacite = 2;
    nbPlaylist =2;

    initPlaylist(&(pPlaylists[1]),"Top70", 3);
    initPlaylist(&(pPlaylists[0]),"MesFavoris", 3);

    t_morceau *p1 = creeMorceau("Yesterday","The_Beatles",1965,125);
    t_morceau *p2 = creeMorceau("London Calling","The clash",1979,200);
    t_morceau *p3 = creeMorceau("Wish You Were here","Pink Floyd",1965,334);

    ajouterMorceau(&pPlaylists[0], p1);
    ajouterMorceau(&pPlaylists[0], p2);
    ajouterMorceau(&pPlaylists[0], p3);

    ajouterMorceau(&pPlaylists[1], p2);
    ajouterMorceau(&pPlaylists[1], p3);

    afficherPlaylist(&pPlaylists[0]);
    afficherPlaylist(&pPlaylists[1]);

    suppMorceau(&(pPlaylists[0]),"Yesterday");
    afficherPlaylist(&pPlaylists[0]);

    suppMorceau(&(pPlaylists[0]),"London Calling");
    afficherPlaylist(&pPlaylists[0]);
    afficherPlaylist(&pPlaylists[1]);

    suppPlaylist(pPlaylists,"Top70");
    
    //printf("HELLO %d\n", nbPlaylist);

    for(int i = 0; i < nbPlaylist; i++){
        afficherPlaylist(&pPlaylists[i]);
    }
    t_morceau *p4 = creeMorceau("Smells Like Teen Spirit","Nirvana",1991,301);
    ajouterMorceau(&pPlaylists[0], p4);

    afficherPlaylist(&pPlaylists[0]);

    redimensionnerPlaylist(&pPlaylists[0], 5);
    afficherPlaylist(&pPlaylists[0]);

    suppPlaylist(pPlaylists,"MesFavoris");
    printf("The end\n");
}
