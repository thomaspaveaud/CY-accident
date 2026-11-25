#include<stdio.h>

typedef struct{	//structure d'age qui contient l'age, le genre et le type de personne
    int age;
    int nb_femme;
    int nb_homme;
    int nb_autre;
    int nb_pieton;
    int nb_passager;
    int nb_conducteur;
} InfoAge;

typedef struct chainon { //chainon d'age
    InfoAge elmt;
    struct chainon * suivant ;
} Chainon;

Chainon * creationChainon(InfoAge a);
Chainon * insertDebut(InfoAge a, Chainon *p1);
