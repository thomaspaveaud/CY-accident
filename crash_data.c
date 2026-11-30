#include "crash_data.h"

Accident* creerAccident(unsigned long long cle) {
    Accident* nouveau = malloc(sizeof(Accident));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : allocation mémoire impossible\n");
        exit(EXIT_FAILURE);
    }
    nouveau->info_accident = cle;
    nouveau->voitures = NULL;
    nouveau->fg = NULL;
    nouveau->fd = NULL;
    nouveau->equilibre = 0;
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
        if (a->fd->equilibre >= 0) return rotationGauche(a);
        else return rotationGaucheDouble(a);
    } else if (a->equilibre <= -2) {
        if (a->fg->equilibre <= 0) return rotationDroite(a);
        else return rotationDroiteDouble(a);
    }
    return a;
}

Accident* insertionAVL(Accident* a, unsigned long long cle, int* h, Accident** trouve) {
    if (a == NULL) {
        *h = 1;
        *trouve = creerAccident(cle);
        return *trouve;
    } 
    else if (cle < a->info_accident) {
        a->fg = insertionAVL(a->fg, cle, h, trouve);
        *h = -*h;
    } 
    else if (cle > a->info_accident) {
        a->fd = insertionAVL(a->fd, cle, h, trouve);
    } 
    else {
        *h = 0;
        *trouve = a;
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

Accident* rechercheAVL(Accident* a, unsigned long long cle) {
    while (a != NULL && a->info_accident != cle) {
        if (cle < a->info_accident) a = a->fg;
        else a = a->fd;
    }
    return a;
}

void libererAVL(Accident* a) {
    if (a == NULL) return;
    libererAVL(a->fg);
    libererAVL(a->fd);
    Voiture* v = a->voitures;
    while (v != NULL) {
        Victime* vic = v->victimes;
        while (vic != NULL) {
            Victime* tmp = vic->suivant;
            free(vic);
            vic = tmp;
        }
        Voiture* tmpV = v->suivant;
        free(v);
        v = tmpV;
    }
    free(a);
}
