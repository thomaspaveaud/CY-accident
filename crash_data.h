#ifndef CRASH_DATA_H
#define  CRASH_DATA_H
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct victime{
  int annee_naiss;
  int type_usager; /*1:conducteur,2:passager,3:pieton*/
  int genre; /*1:homme,2:femme, 3:non renseigné*/
  int type_degat; /*1:indemne,2:tue,3:blessé grave,4:blessé leger*/
  struct victime *suivant;
}Victime;

typedef struct voiture{
   char vehicule_id[4];
   int trajet; /*-1:non rensegnier,1:domi-trav,2:domi-ecole,3:course,4:professionnel,5:loisirs,6:autre*/
   Victime *victimes; /* liste des victimes de cette voiture */
   struct voiture *suivant;
}Voiture; 

typedef struct accident{
   struct accident *fg;
   struct accident *fd;
   int equilibre;
   int annee; //année de l'accident
   int info_accident; //**nombre qui contient collision_id de l'accident**//
   Voiture *voitures; // liste des voitures de l'accident
}Accident; 



//Fonction de creation de structure 
Accident* creerAccident(int annee, int collision_id);
Voiture* creerVoiture(char* id, int trajet);
Victime* creerVictime(int annee_naiss, int type_usager, int genre, int type_degat);

//Fonction gestion AVL
Accident* rotationGauche(Accident* a);
Accident* rotationDroite(Accident* a);
Accident* rotationGaucheDouble(Accident* a);
Accident* rotationDroiteDouble(Accident* a);
Accident* insertionAVL(Accident* a, int annee, int collision_id, int *h);
Accident* rechercheAVL(Accident* a, int annee, int collision_id);
Accident* equilibrerAVL(Accident* a);

//Fonction de gestion des structure victime et voiture
Voiture* chercherVoiture(Voiture* liste, char* id);
int comparerAccident(int annee, int collision_id, Accident* a);
void ajouterVictime(Voiture* v, int annee_naiss, int type_usager, int genre, int type_degat);

//Fonction de fin de programme
void libererVictimes(Victime* v);
void libererVoitures(Voiture* v);
void libererAVL(Accident* a);

// Fonctions pour remplir l'AVL
Accident* chargerAVL(FILE* fichier);

int verifint();
int max(int a, int b);
int min(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);

int compterVictimesVoiture(Voiture* v);
int compterVoituresAccident(Accident* acc, int* total_victimes);
void parcourirAVL(Accident* a, int* nb_accidents, int* nb_voitures, int* nb_victimes);
int maxCollisionIdPourAnnee(Accident* a, int annee);

char* TypeTrajet(int trajet);
char* TypeUsager(int type_usager);
char* TypeGenre(int genre);
char* TypeDegat(int type_degat);
void afficherAccident(Accident* acc);


#endif
