#include "crash_data.h"
int verifint(){
	/**
	Demande à l'utilisateur de saisir un entier, s'assure de la validité de la saisie puis le renvoie.
	Paramètres: Aucun
	**/
    int d=0;
    char c;
    while(1){
        if(scanf("%d%c", &d, &c) == 2 && c ==  '\n' ){ 
            return d;
        }
        else{
            printf("L'entree n'est pas valide, tape un entier :\n");
            while ((c = getchar()) !=  '\n'  && c != EOF);
        }
    }
}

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


 /*on sépare la proceddure parce qu'on a pas que libére l'AVL a libérer mais aussi les structures*/
void libererVictimes(Victime* v) {
  /*on libere la structure victime*/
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
    /* Libere tout l'arbre, parcours suffixe */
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
    /* Permet de compter le nombre de victime par voitures*/
    int nb = 0;
    Victime* vict = v ? v->victimes : NULL;
    while (vict != NULL) {
        nb++;
        vict = vict->suivant;
    }
    return nb;
}

int compterVoituresAccident(Accident* acc, int* total_victimes) {
    /*Permet de compter le nombre de voitures par accident en même temps elle appelle compterVictimesVoiture pour compter le nombre de victimes par voitures*/
    int nb_voitures = 0;
    Voiture* voit = acc ? acc->voitures : NULL;
    while (voit != NULL) {
        nb_voitures++;
        if (total_victimes != NULL) {
            *total_victimes += compterVictimesVoiture(voit);
        }
        voit = voit->suivant;
    }
    return nb_voitures;
}

void parcourirAVL(Accident* a, int* nb_accidents, int* nb_voitures, int* nb_victimes) {
    if (a == NULL) {
        exit(11);
    }
    parcourirAVL(a->fg, nb_accidents, nb_voitures, nb_victimes);

    (*nb_accidents)++;
    int vict_acc = 0;
    int voit_acc = compterVoituresAccident(a, &vict_acc);
    *nb_voitures += voit_acc;
    *nb_victimes += vict_acc;

    printf("Accident (%d, id=%05d) | eq=%04d | voitures=%05d | victimes=%05d\n",
           a->annee, a->info_accident, a->equilibre, voit_acc, vict_acc);

    parcourirAVL(a->fd, nb_accidents, nb_voitures, nb_victimes);
}

char * TypeTrajet(int trajet){
	switch (trajet) {
        case 1: 
        	return "Domicile - travail";
        	break;
        case 2: 
        	return "Domicile - ecole";
        	break;
        case 3: 
        	return "Courses";
        	break;
        case 4: 
        	return "Deplacement professionnel";
        	break;
        case 5: 
        	return "Loisirs";
        	break;
        case 6: 
        	return "Autre";
        	break;
        default: 
        	return "Non renseigne";
    }
}

char* TypeUsager(int type_usager) {
    switch (type_usager) {
        case 1: 
            return "Conducteur";
            break;
        case 2: 
            return "Passager";
            break;
        case 3: 
            return "Pieton";
            break;
        default: 
            return "Non renseigne";
    }
}

char* TypeGenre(int genre) {
    switch (genre) {
        case 1: 
            return "Masculin";
            break;
        case 2: 
            return "Feminin";
            break;
        default: 
            return "Non renseigne";
    }
}

char* TypeDegat(int type_degat) {
    switch (type_degat) {
        case 1: 
            return "Indemne";
            break;
        case 2: 
            return "Mort";
            break;
        case 3: 
            return "Blesse grave";
            break;
        case 4: 
            return "Blesse leger";
            break;
        default: 
            return "Non renseigne";
    }
}

void afficherAccident(Accident* acc) {
    if (acc == NULL) {
        printf("\nAucun accident trouve pour cette annee et cet identifiant.\n");
        exit(13);
    }

    printf("\nRecapitulatif accident n°%d de l'année %d  \n", acc->info_accident, acc->annee);
    Voiture* v = acc->voitures;
    int num_voiture = 1;
    while (v != NULL) {
        printf("\n  Vehicule n°%02d ==> ID : %s cet voiture effectué un trajet du type : %s \n", num_voiture++, v->vehicule_id, TypeTrajet(v->trajet), v->trajet);

        if (v->victimes == NULL) {
            printf("==> Aucune victime associee a ce vehicule.\n");
        } 
        
        else {
            Victime* vict = v->victimes;
            int num_victime = 1;
            while (vict != NULL) {
                printf("    - Victime %d : %s | Genre : %s | Gravite : %s", num_victime++, TypeUsager(vict->type_usager), TypeGenre(vict->genre), TypeDegat(vict->type_degat));
                if (vict->annee_naiss > 0) {
                    int age = acc->annee - vict->annee_naiss;
                    printf(" | Naissance : %d (age ~%d ans)", vict->annee_naiss, age);
                } else {
                    printf(" | Naissance inconnue !!!");
                }
                printf("\n");
                vict = vict->suivant;
            }
        }
        v = v->suivant;
    }
}

int maxCollisionIdPourAnnee(Accident* a, int annee) {
    if (a== NULL){
    	return -1;
    }
    int maxGauche = maxCollisionIdPourAnnee(a->fg, annee);
    int maxDroite = maxCollisionIdPourAnnee(a->fd, annee);
    int maxCourant = -1;
    if (a->annee == annee) {
        maxCourant = a->info_accident;
    }

    int res = max3(maxCourant, maxGauche, maxDroite);
    return res;
}


int main() {
    FILE* fichier = fopen("cy_crash_tech_big_shuffled.csv", "r");
    if (fichier == NULL) {
        printf("\nErreur dans l'ouverture du fichier\n");
        exit(10);
    }
    Accident* racine = chargerAVL(fichier);
    fclose(fichier);

    printf("\nBonjour, vous venez d'arriver dans le mode 'CRASH_DATA'.\n");

    int continuer = 1;
    while (continuer) {
        int annee = 0;
        int collision_id = 0;
	//Premiere boucle qui permet de chercher un accidnet par année
        printf("\n--- Nouvelle recherche d'accident ---\n");
        printf("\nQuelle est l'année de l'accident que vous recherché\n");
        annee = verifint();
        while (annee < 2005 || annee >2024) {
            printf("\nLes accident sont entre 2005 et 2024 veuillez resaisir une année\n");
            annee = verifint();
        }
        //Deuxième boucle qui permet de rechercher un accidnet par numéro
        printf("\nQuelle est le numéro de l'accident que vous recherché\n");
        int maxId = maxCollisionIdPourAnnee(racine, annee);
        collision_id = verifint();
        while (collision_id <= 0 || collision_id > maxId) {
            printf("\nLes accident sont entre 0 et %d veuillez resaisir une année\n", maxId);
            collision_id = verifint();
        }

        Accident* trouve = rechercheAVL(racine, annee, collision_id);
        afficherAccident(trouve);

        int reponse = -1;
        
        while (reponse != 0 && reponse != 1) {
            printf("\n1. Continué vers la recherhce d'un nouvelle accident\n2. Sortir du mode \n");
            reponse = verifint();
            if (reponse == 2){
            	reponse = 0;
            }
        }
        continuer = reponse;
    }

    libererAVL(racine);
    printf("\nAu revoir !\n");
}
