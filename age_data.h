#include<stdio.h>
#include<stdlib.h>
/**
Structure qui contient l'âge, le genre et le type d'une personne.
**/

typedef struct chainon_age {//chainon d'une liste chainée contenant un Infoage
    int genre;
    int type;
    struct chainon_age * suivant ;
} Chainon_age;

typedef struct chainon {//chainon d'une liste chainée contenant une liste chainée
    Chainon_age * elmt;
    int age;
    struct chainon * suivant ;
} Chainon;



Chainon * creationChainon(int age_victime, Chainon_age * liste);
Chainon_age * creerChainonAge(int genre_victime,int type_victime);
int verifint();
Chainon * remplirListe(Chainon * liste,  char * fichier);
void filtre(Chainon *pliste);
void afficheFiltre(Chainon *pliste,int filtre_genre,int filtre_type);
int main(); // A SUPPRIMER (fonction main temporaire pour tester le code)
