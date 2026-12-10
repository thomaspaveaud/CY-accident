#include "age_data.h"

Chainon * creationChainon(int age_victime, Chainon_age * liste){//creer un chainon qui contient un age et une liste chainee
	Chainon *n = malloc(sizeof(Chainon));
	if (n == NULL){
		exit(1);
	}
	n->age = age_victime;
	n->elmt=liste;
	n->suivant = NULL;
	return n;
}




Chainon_age * creerChainonAge(int genre_victime,int type_victime){//creer un chainon qui contient le genre et le type de la victime
	Chainon_age *n = malloc(sizeof(Chainon_age));
	if (n == NULL){
		exit(1);
	}
	n->genre=genre_victime;
	n->type=type_victime;
	n->suivant = NULL;
	return n;
}


/**
Incrémente une structure InfoAge avec le genre et le type de personne, puis la retourne.
Paramètres: info, type, genre

InfoAge incrementerInfoAge(InfoAge info, int type, int genre){
	//incremente le type
	switch(type){
		case (1):
			info.nb_conducteur++;
			break;
		case (2):
			info.nb_passager++;
			break;
		case (3):
			info.nb_pieton++;
			break;
	}

	//incremente le genre
	switch(genre){
		case (1):
			info.nb_homme++;
			break;
		case (2):
			info.nb_femme++;
			break;
		default:
			info.nb_genre_inconnu++;
			break;
	}
	
	return info;
}

**/


/*
Chainon* insertInfoAge(int annee, int naissance, Chainon *liste){
	Chainon *n=creationChainon(creerInfoAge(annee,naissance));
	Chainon *p1=liste;
	Chainon *p=liste;
	while (p1->suivant!=NULL && p1->suivant->elmt.age < n->elmt.age){
		p1=p1->suivant;
	}
	if (p1->suivant!=NULL){
		p=p1->suivant;
		p1->suivant=n;
		n=p;
	}
	else{
		p1->suivant=n;
	}
		return liste;
}
*/
/**
Lit le fichier, remplit la liste fournie avec les données et la renvoie.
Paramètres: liste (la liste dynamique qu'on va remplir)
**/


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

Chainon * remplirListe(Chainon * liste){

	// ***** Initialisation des variables *****
	int test;
	int annee,b,c,d,type,g,genre,naissance,j; 
	Chainon *p=liste;

	// *****Lecture du fichier et enregistrement des données dans la liste *****
	
	FILE *f=fopen("cy_crash_tech_big_shuffled.csv", "r");
	if(f == NULL){
		exit(1);
	}
	char debut[1000];
	fgets(debut,999,f);
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &b, &c, &d, &type, &g, &genre, &naissance, &j) == 9){//parcours le fichier jusqu'a la fin
		if(annee-naissance<200){//pour eviter les annee de naissance non definie
			if (liste == NULL){ //si la liste chainee n'existe pas on la cree et on incremente l'infoAge correspondant
				Chainon_age *a=creerChainonAge(genre,type);
				liste = creationChainon(annee-naissance,a);
			}
			else{
				if(liste->age>annee-naissance){//si le chainon a rajouter est avant le premier chainon on le creer on l'insert au debut et on l'incremente
					Chainon *n= creationChainon(annee-naissance,creerChainonAge(genre,type));
					n->suivant= liste;
					liste=n;
				}
				else if (liste->age==annee-naissance){//sinon si l'age est deja le premier chainon, ajoute directement la victime
					Chainon_age *a = creerChainonAge(genre,type);
					a->suivant=liste->elmt;
					liste->elmt=a;
				
				}
				else{//sinon on parcours la liste
				Chainon *p1=liste;
					while ((p1->suivant !=NULL) && (p1->suivant->age < annee-naissance)){//parcours la liste chainee pour trouver l'age
						p1=p1->suivant;
					}
					if (p1->suivant!=NULL && p1->suivant->age==annee-naissance){//si l'age existe deja on ajoute un chainon_age à la liste chainee correspondante
						Chainon_age *a=creerChainonAge(genre,type);
						a->suivant=p1->suivant->elmt;
						p1->suivant->elmt=a;
					}
					else{ //sinon on creer un nouveau chainon
						Chainon *n=creationChainon(annee-naissance,creerChainonAge(genre,type));
						if (p1->suivant==NULL){//si c'est le plus grand chainon on l'ajoute a la fin
							p1->suivant=n;
						}
						else{//sinon on l'ajoute au milieu
							n->suivant=p1->suivant;
							p1->suivant=n;
						}
					}
				}
			}
		}
	}
	return liste;
}




void filtre(Chainon *pliste){//demande les filtre voulue à l'utilisateur
	int type;
	int genre;
	int filtre_type;
	int filtre_genre;
	do{
		printf("Tapez 0 pour pas de filtre sur le genre 1 pour un filtre sur les hommes, 2 pour un filtre sur les femmes ,3 pour un filtre sur les non renseignes\n");
		filtre_genre=verifint();
	}while (filtre_genre != 1 && filtre_genre != 2 && filtre_genre != 3 && filtre_genre !=0 );
	do{
		printf("Tapez 0 pour pas de filtre sur le type 1 pour un filtre sur les conducteurs, 2 pour un filtre sur les passagers ,3 pour un filtre sur les pietons\n");
		filtre_type=verifint();
	}while (filtre_type != 1 && filtre_type != 2 && filtre_type != 3 && filtre_type !=0 );
	afficheFiltre(pliste,filtre_genre,filtre_type);
}

void afficheFiltre(Chainon *pliste,int filtre_genre,int filtre_type){//avec la tranche d'age montre les pourcentage par rapport au filtre
	int total_victime;
	int victime_filtree;
	int tranche_age;
	float pourcentage;
    Chainon *p1=pliste;
    do {//demande la tranche d'age a l'utilisateur
		printf("Choisissez la taille des tranches d'age que vous voulez entre 1 et 100\n");
		tranche_age = verifint();
	} while (tranche_age < 1 || tranche_age > 100);

	int borne_debut = 0;
	int premiere_tranche = 1;

	while (p1 != NULL) {//parcours la liste chainee
		int borne_fin;
		if (premiere_tranche==1) {//evite le probleme de tourner en rond si tranche_age vaut 1;
			borne_fin = borne_debut + tranche_age;
			premiere_tranche = 0;
		} else {
			borne_debut = borne_debut + 1;
			borne_fin = borne_debut + tranche_age - 1;
		}
		while (p1->age > borne_fin) {//parcours chaques tranches
			borne_debut = borne_fin + 1;
			borne_fin = borne_debut + tranche_age - 1;
		}

		total_victime = 0;
		victime_filtree = 0;
		printf("\nPour les personnes entre %d ans et %d ans : ", borne_debut, borne_fin);

		while (p1 != NULL && p1->age <= borne_fin) {
			Chainon_age *p_age = p1->elmt;
			while (p_age != NULL) {
				total_victime++;
				if ((filtre_genre == p_age->genre || filtre_genre == 0) && (filtre_type == p_age->type || filtre_type == 0)) {
					victime_filtree++;
				}
				p_age = p_age->suivant;
			}
			p1 = p1->suivant;
		}
		if(total_victime>0){
			pourcentage=((float)victime_filtree/total_victime)*100.0f;
		}
		else{
			pourcentage=0.00f;
		}
		printf("il ya %04f %%", pourcentage);
		switch(filtre_type){
			case (0):
				if(filtre_genre==1){
					printf("homme");
				}
				else if(filtre_genre==2){
					printf("femme");
				}
				else if(filtre_genre==3){
					printf("victime de genre non renseigne");
				}
				else{
					printf("victime");
				}
				break;
			case (1):
				if(filtre_genre==1){
					printf("conducteurs");
				}
				else if(filtre_genre==2){
					printf("conductrices");
				}
				else if(filtre_genre==3){
					printf("conducteurs de genre non renseigne");
				}
				else{
					printf("conducteur de tout genre confondu");
				}
				break;
			case (2):
				if(filtre_genre==1){
					printf("passagers");
				}
				else if(filtre_genre==2){
					printf("passagères");
				}
				else if (filtre_genre==3){
					printf("passagers de genre non renseigne");
				}
				else{
					printf("passagers de tout genre confondu");
				}
				break;
			case (3):
				if(filtre_genre==1){
					printf("pietons");
				}
				else if(filtre_genre==2){
					printf("pietonnes");
				}
				else if (filtre_genre==3){
					printf("pietons de genre non renseigne");
				}
				else{
					printf("pietons de tout genre confondu");
				}
				break;
		}
		printf("\n");
		borne_debut=borne_fin;
    }
}

void libererListeAge(Chainon_age *liste_age) {//libere la liste chainee d'age
    Chainon_age *temp;
    while (liste_age != NULL) {
        temp = liste_age->suivant;
        free(liste_age);
        liste_age = temp;
    }
}

void libererListe(Chainon *liste) {//libere la liste chainee
    Chainon *temp;
    while (liste != NULL) {
        temp = liste->suivant;
        libererListeAge(liste->elmt);
        free(liste);
        liste = temp;
    }
}

/**
A SUPPRIMER
Fonction main temporaire pour tester le code.
**/
int main(){
	Chainon *pliste=NULL;
	pliste=remplirListe(pliste);
	printf(" \n-------------------\n");
	filtre(pliste);
	printf(" \n-------------------\n");
	libererListe(pliste);
	pliste=NULL;
	return 0;
}
