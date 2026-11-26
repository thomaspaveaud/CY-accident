
#define  CRASH_DATA_H
#include <stdlib.h>

typedef struct victime{
  int annee_naiss;
  int type_usager; //**1:conducteur,2:passager,3:pieton**//
  int genre; //**1:homme,2:femme, 3:non renseigné**//
  int type_degat; //**1:indemne,2:tue,3:blessé grave,4:blessé leger***//
  struct victime*suivant;
}Victime;

typedef struct voiture{
   char vehicule_id[4];
   int trajet;//**-1:non rensegnier,1:domi-trav,2:domi-ecole,3:course,4:professionnel,5:loisirs,6:autre**//
   struct voiture*suivant;
}Voiture; 

typedef struct accident{
   struct accident*fg;
   struct accident *fd;
   int hauteur;
   int info_accident;//**nombre qui contient collision_id+année de l'accident**//
}Accident; 
