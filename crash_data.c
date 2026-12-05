#include "crash_data.h"
#include <string.h>

Accident* creerAccident(int annee, int collision_id) {
    /*creation d'un noeud de AVL accident*/
    Accident* nouveau = malloc(sizeof(Accident));
    if (nouveau == NULL) {
        printf("Erreur : allocation memoire impossible\n");
        exit(1);
    }
    nouveau->fg = NULL;
    nouveau->fd = NULL;
    nouveau->equilibre = 0;
    nouveau->annee = annee;
    nouveau->info_accident = collision_id;
    nouveau->voitures = NULL;
    return nouveau;
}

Voiture* creerVoiture(char* id, int trajet) {
    /*creer d'un chainon voiture*/
    if (strlen(id) > 3) { // vehicule_id ne peut faire que 3 caracteres
        printf("Erreur : identifiant de vehicule trop long (%s)\n", id);
        exit(1);
    }
    Voiture* nouveau = malloc(sizeof(Voiture));
    if (nouveau == NULL) {
        printf("Erreur : allocation memoire impossible\n");
        exit(1);
    }
    strcpy(nouveau->vehicule_id, id);
    nouveau->trajet = trajet;
    nouveau->victimes = NULL;
    nouveau->suivant = NULL;
    return nouveau;
}

Voiture* chercherVoiture(Voiture* liste, char* id) {
    /* Cherche une voiture par son identifiant dans la liste.
    Renvoie la voiture trouvee, ou NULL si elle n'existe pas */
    Voiture* courant = liste;
    while (courant != NULL) {
        if (strcmp(courant->vehicule_id, id) == 0) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

Victime* creerVictime(int annee_naiss, int type_usager, int genre, int type_degat) {
    /*fonction qui creer un chaion victime et qui le retourne*/
    Victime* nouvelle = malloc(sizeof(Victime));
    if (nouvelle == NULL) {
        printf("Erreur : allocation memoire impossible\n");
        exit(1);
    }
    nouvelle->annee_naiss = annee_naiss;
    nouvelle->type_usager = type_usager;
    nouvelle->genre = genre;
    nouvelle->type_degat = type_degat;
    nouvelle->suivant = NULL;
    return nouvelle;
}

/** Fonctions qui permettent d'avoir le min et max, qui vont servir pour les rotation*/
int max(int a,int b){return(a>b)?a:b;}
int min(int a,int b){ return(a<b)?a:b;}
int max3(int a,int b,int c){return max(max(a,b),c);}
int min3(int a,int b, int c){return min(min(a,b),c);}



Accident* rotationGauche(Accident* a) {
    /*Fonction qui sert a equilibrer l'avl si desequilibre a droite*/
    int equilibreA, equilibrePivot;
    Accident* pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;
    equilibreA = a->equilibre;
    equilibrePivot = pivot->equilibre;
    a->equilibre= equilibreA-max(equilibrePivot,0)-1;
    pivot->equilibre = min3(equilibreA-2,equilibreA+equilibrePivot-2,equilibrePivot-1); 
    return pivot;
}

Accident* rotationDroite(Accident* a) {
     /*Fonction qui sert a equilibrer l'avl si desequilibre a gauche */
    int equilibreA, equilibrePivot;
    Accident* pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;
    equilibreA = a->equilibre;
    equilibrePivot = pivot->equilibre;
    a->equilibre= equilibreA-min(equilibrePivot,0)+1;
    pivot->equilibre=max3(equilibreA+2,equilibreA+equilibrePivot+2,equilibrePivot+1);
  
    return pivot;
}

Accident* rotationGaucheDouble(Accident* a) {
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

Accident* rotationDroiteDouble(Accident* a) {
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

Accident* equilibrerAVL(Accident* a) {
    if (a->equilibre >= 2) {
        if (a->fd->equilibre >= 0){
            return rotationGauche(a);
        }
        else {
            return rotationGaucheDouble(a);
        }
    } else if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0){ 
            return rotationDroite(a);
        }
        else {
            return rotationDroiteDouble(a);
        }
    }
    return a;
}

int comparerAccident(int annee, int collision_id, Accident* a) {
    /* Compare (annee, collision_id) avec l'accident a. Sert à l'insertion dans l'AVL.
    Renvoie -1 si plus petit, 1 si plus grand, 0 si c'est le meme accident */
    if (annee < a->annee) {
        return -1;
    }
    if (annee > a->annee) {
        return 1;
    }
    if (collision_id < a->info_accident) {
        return -1;
    }
    if (collision_id > a->info_accident) {
        return 1;
    }
    return 0;
}

Accident* insertionAVL(Accident* a, int annee, int collision_id, int* h) {
    if (a == NULL) {
        *h = 1;
        return creerAccident(annee, collision_id);
    }
    int cmp = comparerAccident(annee, collision_id, a);
    if (cmp < 0) {
        a->fg = insertionAVL(a->fg, annee, collision_id, h);
        *h = -*h;
    } else if (cmp > 0) {
        a->fd = insertionAVL(a->fd, annee, collision_id, h);
    } else {
        *h = 0;
        return a;
    }
    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        a = equilibrerAVL(a);
        if (a->equilibre == 0) *h = 0;
        else *h = 1;
    }
    return a;
}

Accident* rechercheAVL(Accident* a, int annee, int collision_id) {
    if (a == NULL) {
        return NULL;
    }
    int cmp = comparerAccident(annee, collision_id, a);
    if (cmp < 0) {
        return rechercheAVL(a->fg, annee, collision_id);
    } else if (cmp > 0) {
        return rechercheAVL(a->fd, annee, collision_id);
    }
    return a;
}


 /***on sépare la proceddure parce qu'on a pas que libére l'AVL a libérer mais aussi les structures**/
void libererVictimes(Victime* v) {
  /**on libere la structure victime*/
    while (v != NULL) {
        Victime* tmp = v->suivant;
        free(v);
        v = tmp;
    }
}

void libererVoitures(Voiture* v) {
    /*on libere la structure voiture*/
    while (v != NULL) {
        Voiture* tmp = v->suivant;
        libererVictimes(v->victimes);
        free(v);
        v = tmp;
    }
}

void libererAVL(Accident* a) {
    /* Libere tout l'arbre, parcours postfixe */
    if (a == NULL) {
        return;
    }
    libererAVL(a->fg);
    libererAVL(a->fd);
    libererVoitures(a->voitures);
    free(a);
}



void ajouterVictime(Voiture* v, int annee_naiss, int type_usager, int genre, int type_degat) {
    /* Ajoute une victime à la liste des victimes du véhicule  */
    if (v == NULL) {
        printf("Erreur : pointeur voiture NULL lors de l'ajout d'une victime\n");
        exit(1);
    }
    
    Victime* nouvelle = creerVictime(annee_naiss, type_usager, genre, type_degat);
    nouvelle->suivant = v->victimes;
    v->victimes = nouvelle;
}

