#include "crash_data.h"

Accident* creerAccident(int annee, int collision_id) {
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

Accident* rotationGauche(Accident* a) {
    Accident* pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;
    int eqA = a->equilibre;
    int eqP = pivot->equilibre;
    int max = eqP;
    if (max < 0) max = 0;
    int min = eqA - 2;
    if (min > eqA + eqP - 2) min = eqA + eqP - 2;
    if (min > eqP - 1) min = eqP - 1;
    a->equilibre = eqA - 1 - max;
    pivot->equilibre = min;
    a = pivot;
    return a;
}

Accident* rotationDroite(Accident* a) {
    Accident* pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;
    int eqA = a->equilibre;
    int eqP = pivot->equilibre;
    int min = eqP;
    if (min > 0) min = 0;
    int max = eqA + 2;
    if (max < eqA + eqP + 2) max = eqA + eqP + 2;
    if (max < eqP + 1) max = eqP + 1;
    a->equilibre = eqA + 1 - min;
    pivot->equilibre = max;
    a = pivot;
    return a;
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

void libererVictimes(Victime* v) {
    while (v != NULL) {
        Victime* tmp = v->suivant;
        free(v);
        v = tmp;
    }
}

void libererVoitures(Voiture* v) {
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
