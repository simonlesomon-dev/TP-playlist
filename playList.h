#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "morceau.h"

typedef struct {
    char *pNom;
    int capacite;
    int nbMorceaux;
    t_morceau **ppMorceaux;
} t_playlist;

void suppPlaylist(t_playlist *pPlaylists,char *nom);
void ajouterPlaylist(t_playlist *pPlaylists, char* pNom, int capacite);
void initPlaylist(t_playlist *pPlaylists, char *pNom, int capacite);
void redimensionnerPlaylist(t_playlist *pPlaylist, int nvCapacite);

#endif