#include<stdio.h>
#include<stdlib.h>
/**
Structure qui contient l'âge, le genre et le type d'une personne.
**/

typedef struct chainon_age {//chainon d'une liste chainée contenant un Infoage
    int genre;
    int type;
    struct chainon_age * suivant ;
} chainon_age;

typedef struct chainon {//chainon d'une liste chainée contenant une liste chainée
    chainon_age elmt;
    int age;
    struct chainon * suivant ;
} Chainon;




Chainon * creationChainon(InfoAge info);
InfoAge creerInfoAge(int annee_actuelle,int annee_de_naissance);
InfoAge incrementerInfoAge(InfoAge info, int type, int genre);
Chainon* insertInfoAge(int anne, int naissance, Chainon *liste);
Chainon * remplirListe(Chainon * liste);
void afficheListe(Chainon *pliste);
int main(); // A SUPPRIMER (fonction main temporaire pour tester le code)
