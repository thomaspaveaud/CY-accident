#include<stdio.h>
#include<stlib.h>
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
InfoAge CreerInfoAge(int annee_actuelle,int annee_de_naissance);
InfoAge IncrementerInfoAge(InfoAge *info, int type, int genre);
Chainon* insertInfoAge(int anne, int naissance, Chainon *liste);
Chainon * remplirListe(Chainon * liste);
void afficheListe(Chainon *pliste);
int max2int(int a,int b); // A SUPPRIMER (déjà créée dans YEAR_DATA.c, l'importer au lieu de la réécrire)
int nb_type_personne(chainon *,int annee);
int main(); // A SUPPRIMER (fonction main temporaire pour tester le code)
