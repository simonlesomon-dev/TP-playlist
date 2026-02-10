#ifndef MORCEAU_H
#define MORCEAU_H

typedef struct {
    int nbReference;
    char *pTitre;
    char *pInterpretre;
    int annee;
    int duree_titre; //secondes
    //char *fichierMusique;
} t_morceau;


t_morceau *creeMorceau(char *pTitre, char *pInterpretre, int annee, int duree_titre);
void suppMorceau(t_playlist *pPlaylists, char *pTitre);
void ajouterMorceau(t_playlist *pPlaylists, t_morceau *pMorceau);
void initMorceau(t_morceau *pMorceau, char *pTitre, char *pInterpretre, int annee, int duree_titre);

#endif