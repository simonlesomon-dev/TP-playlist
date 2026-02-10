#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct {
    int nbReference;
    char *pTitre;
    char *pInterpretre;
    int annee;
    int duree_titre; //secondes
    //char *fichierMusique;
} t_morceau;

typedef struct {
    char *pNom;
    int capacite;
    int nbMorceaux;
    t_morceau **ppMorceaux;
} t_playlist;

int nbPlaylist;
t_playlist *pPlaylists;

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

t_morceau *creeMorceau(char *pTitre, char *pInterpretre, int annee, int duree_titre){
    t_morceau *pMorceau = malloc(sizeof(t_morceau));
    initMorceau(pMorceau, pTitre, pInterpretre,annee,duree_titre);
    return pMorceau;
}

void afficherPlaylist(t_playlist *pPlaylists){
    printf("Playlist %s\t%d\n",pPlaylists->pNom, pPlaylists->nbMorceaux);
    for( int i = 0; i< pPlaylists->nbMorceaux; i++){
        t_morceau *pMorceau = pPlaylists->ppMorceaux[i];
        printf("%s\t%d\n", pMorceau->pTitre, pMorceau->nbReference);
    }
    printf("\n");
}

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
