#include "crash_data.h"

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



int estUnNombre(char* s) {
    /* Renvoie 1 si s est un nombre entier, 0 sinon.*/
    int i = 0;
    if (s[0] == '-') { // dans le cas d'un nombre négatif
        i = 1;
    }
    if (s[i] == '\0') {
        return 0;
    }
    while (s[i] != '\0') {
        if (s[i] < '0' || s[i] > '9') {
            return 0;
        }
        i++;
    }
    return 1;
}



int lireEntier(char* s) {
    /* Pour les champs facultatifs : la valeur si c'est un nombre, -1 sinon */
    if (estUnNombre(s)) {
        return atoi(s); // atoi est une fonction qui convertit une chaîne de caractère en entier
    }
    return -1;
}



Accident* chargerAVL(FILE* fichier) {
    /* Lit le fichier et remplit l'AVL.
       Une ligne = une victime : on trouve son accident (ou on le crée si pas trouvé),
       puis sa voiture dans l'accident, puis on ajoute la victime à la voiture. 
    */
    
    char ligne[256];
    char* champs[9];
    int num_ligne = 1; // pas 0 car on saute l'en-tête
    Accident* racine = NULL;

    if (fgets(ligne, 256, fichier) == NULL) { // le fichier est vide
        return NULL;
    }

    /*
        On lit le fichier ligne par ligne 
    */
    while (fgets(ligne, 256, fichier) != NULL) {
        num_ligne++;

        ligne[strcspn(ligne, "\n")] = '\0'; // on enlève le '\n'
        if (ligne[0] == '\0') { // la ligne est vide, donc on passe à la ligne suivante
            continue;
        }

        /* 
            Decoupage sur les ';' 
        */
        int nb_champs = 1;
        champs[0] = ligne;
        for (int i = 0; ligne[i] != '\0'; i++) {
            if (ligne[i] == ';') {
                ligne[i] = '\0';
                if (nb_champs < 9) {
                    champs[nb_champs] = &ligne[i + 1];
                }
                nb_champs++;
            }
        }
        if (nb_champs != 9) {
            printf("Erreur ligne %d : il faut 9 colonnes, il y en a %d\n", num_ligne, nb_champs);
            exit(3);
        }

        /*
            Vérifications des variables annee, collision_id et vehicule_id 
        */
        if (!estUnNombre(champs[0]) || !estUnNombre(champs[1])) {
            printf("Erreur ligne %d : annee ou collision_id invalide\n", num_ligne);
            exit(3);
        }
        if (champs[2][0] == '\0' || strlen(champs[2]) > 3) {
            printf("Erreur ligne %d : vehicule_id invalide\n", num_ligne);
            exit(3);
        }

        /*
            On lit les variables de la ligne et les mets dans le bon type 
        */
        int annee = atoi(champs[0]); // atoi est une fonction qui convertit une chaîne de caractères en entier
        int collision_id = atoi(champs[1]);
        char* id_voiture = champs[2];
        // champs[3] (location) ne sert pas pour CRASH_DATA
        int type_usager = lireEntier(champs[4]);
        int type_degat = lireEntier(champs[5]);
        int genre = lireEntier(champs[6]);
        int annee_naiss = lireEntier(champs[7]);
        int trajet = lireEntier(champs[8]);

        if (annee < 2005 || annee > 2024) { // on ignore la ligne car c'est hors de la période étudiée
            continue;
        }
        if (genre != 1 && genre != 2) { // non renseigné
            genre = 3;
        }
        if (trajet == 0) { // non renseigné
            trajet = -1;
        }

        // la lecture et le nettoyage des données sont finis : on procède au remplissage de l'arbre
        
        /* 
             1) L'accident : on le cherche, s'il n'existe pas on le crée et l'insère. 
        */
        Accident* acc = rechercheAVL(racine, annee, collision_id);
        if (acc == NULL) {
            int h = 0;
            racine = insertionAVL(racine, annee, collision_id, &h);
            acc = rechercheAVL(racine, annee, collision_id);
        }

        /* 
            2) La voiture : on la cherche dans la liste de l'accident, si elle n'y est pas on la crée et on l'ajoute 
        */
        Voiture* v = chercherVoiture(acc->voitures, id_voiture);
        if (v == NULL) {
            v = creerVoiture(id_voiture, trajet);
            v->suivant = acc->voitures;
            acc->voitures = v;
        }

        /*
            3) La victime 
        */
        ajouterVictime(v, annee_naiss, type_usager, genre, type_degat);
    }
    return racine;
}



int compterVictimesVoiture(Voiture* v) {
    int nb = 0;
    Victime* cour = v ? v->victimes : NULL;
    while (cour != NULL) {
        nb++;
        cour = cour->suivant;
    }
    return nb;
}

int compterVoituresAccident(Accident* acc, int* total_victimes) {
    int nb_voitures = 0;
    Voiture* cour = acc ? acc->voitures : NULL;
    while (cour != NULL) {
        nb_voitures++;
        if (total_victimes != NULL) {
            *total_victimes += compterVictimesVoiture(cour);
        }
        cour = cour->suivant;
    }
    return nb_voitures;
}

void parcourirAVL(Accident* a, int* nb_accidents, int* nb_voitures, int* nb_victimes) {
    if (a == NULL) {
        return;
    }
    parcourirAVL(a->fg, nb_accidents, nb_voitures, nb_victimes);

    (*nb_accidents)++;
    int vict_acc = 0;
    int voit_acc = compterVoituresAccident(a, &vict_acc);
    *nb_voitures += voit_acc;
    *nb_victimes += vict_acc;

    printf("Accident (%d, id=%05d) | eq=%05d | voitures=%05d | victimes=%05d\n",
           a->annee, a->info_accident, a->equilibre, voit_acc, vict_acc);

    parcourirAVL(a->fd, nb_accidents, nb_voitures, nb_victimes);
}

int main() {
    char* chemin_csv = "cy_crash_tech_small_shuffled.csv";
    FILE* fichier = fopen(chemin_csv, "r");
    if (fichier == NULL) {
        perror("Erreur ouverture CSV");
        return EXIT_FAILURE;
    }

    Accident* racine = chargerAVL(fichier);
    fclose(fichier);

    if (racine == NULL) {
        printf("AVL vide (aucune donnee chargee).\n");
        return EXIT_FAILURE;
    }

    int total_accidents = 0;
    int total_voitures = 0;
    int total_victimes = 0;

    printf("=== Parcours infixe de l'AVL ===\n");
    parcourirAVL(racine, &total_accidents, &total_voitures, &total_victimes);

    printf("\n=== Resume global ===\n");
    printf("Accidents charges : %d (attendu sur le CSV : 10)\n", total_accidents);
    printf("Voitures chargees : %d (attendu sur le CSV : 17)\n", total_voitures);
    printf("Victimes chargees : %d (attendu sur le CSV : 25)\n", total_victimes);

    /* Test de recherche sur un accident connu du CSV (ex: 2005, collision_id 4) */
    Accident* cible = rechercheAVL(racine, 2005, 4);
    printf("\n=== Test recherche (2005, collision_id=4) ===\n");
    if (cible != NULL) {
        printf("Accident trouve ! Voitures associees :\n");
        for (Voiture* v = cible->voitures; v != NULL; v = v->suivant) {
            printf("  - Vehicule ID='%s', trajet=%d, nb_victimes=%d\n",
                   v->vehicule_id, v->trajet, compterVictimesVoiture(v));
        }
        Voiture* v1 = chercherVoiture(cible->voitures, "1");
        printf("  Recherche vehicule '1' : %s\n", v1 ? "OK" : "NON TROUVE");
    } else {
        printf("Accident (2005, 4) non trouve.\n");
    }

    libererAVL(racine);
    printf("\nMemoire liberee proprement.\n");
    return EXIT_SUCCESS;
}
