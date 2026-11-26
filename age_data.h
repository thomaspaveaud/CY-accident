#include<stdio.h>
#include<stdlib.h>
/**
Structure qui contient l'âge, le genre et le type d'une personne.
**/
typedef struct{
    int age;
    int nb_femme;
    int nb_homme;
    int nb_genre_inconnu;
    int nb_pieton;
    int nb_passager;
    int nb_conducteur;
} InfoAge;

/**
Structure d'un chaînon qui contient une structure InfoAge.
**/
typedef struct chainon {
    InfoAge elmt;
    struct chainon * suivant ;
} Chainon;


Chainon * creationChainon(InfoAge info);
InfoAge creerInfoAge(int annee_actuelle,int annee_de_naissance);
InfoAge incrementerInfoAge(InfoAge info, int type, int genre);
Chainon* insertInfoAge(int anne, int naissance, Chainon *liste);
Chainon * remplirListe(Chainon * liste);
void afficheListe(Chainon *pliste);
int main(); // A SUPPRIMER (fonction main temporaire pour tester le code)
