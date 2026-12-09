#include<stdio.h>
#include<stdlib.h>
/**
Structure qui contient l'âge, le genre et le type d'une personne.
**/
typedef struct{
    int femme;
    int homme;
    int genre_inconnu;
    int pieton;
    int passager;
    int conducteur;
} InfoVictime;

typedef struct chainon {//chainon d'une liste chainée contenant une liste chainée
    chainon elmt;
    int age;
    struct chainon * suivant ;
} Chainon;

typedef struct chainon_age {//chainon d'une liste chainée contenant un Infoage
    InfoAge elmt;
    struct chainon_age * suivant ;
} chainon_age;


Chainon * creationChainon(InfoAge info);
InfoAge creerInfoAge(int annee_actuelle,int annee_de_naissance);
InfoAge incrementerInfoAge(InfoAge info, int type, int genre);
Chainon* insertInfoAge(int anne, int naissance, Chainon *liste);
Chainon * remplirListe(Chainon * liste);
void afficheListe(Chainon *pliste);
int main(); // A SUPPRIMER (fonction main temporaire pour tester le code)
