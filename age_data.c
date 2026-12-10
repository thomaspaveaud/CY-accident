#include "age_data.h"

/**
Crée un nouveau chaînon à partir d'une structure InfoAge.
Paramètres: info (une structure InfoAge)
**/
Chainon * creationChainon(int age_victime){
	Chainon *n = malloc(sizeof(Chainon));
	if (n == NULL){
		exit(1);
	}
	n->age = age_victime;
	n->suivant = NULL;
	return n;
}


/*
Crée une structure InfoAge et la retourne, avec l'âge initialisé et le reste des variables à 0.
Paramètres: annee_actuelle et annee_de_naissance (avec lesquelles on calcule l'âge)
*/

Chainon creerChainon(int annee_actuelle,int annee_de_naissance){
	Chainon info_age;
	info_age->age=annee_actuelle - annee_de_naissance;
	return age;
}

Chainon_age creerInfoAge(int annee_actuelle,int annee_de_naissance){
	Chainon_age victime;
	info.age = annee_actuelle - annee_de_naissance;
	info.femme = 0;
	info.homme = 0;
	info.genre_inconnu = 0;
	info.pieton = 0;
	info.passager = 0;
	info.conducteur = 0;
	return victime;
}

/**
Incrémente une structure InfoAge avec le genre et le type de personne, puis la retourne.
Paramètres: info, type, genre
**/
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
Chainon * remplirListe(Chainon * liste){

	// ***** Initialisation des variables *****
	int test;
	int annee,b,c,d,type,g,genre,naissance,j; 
	Chainon *p=liste;

	// *****Lecture du fichier et enregistrement des données dans la liste *****
	
	FILE *f=fopen("cy_crash_tech_small_shuffled.csv", "r");
	if(f == NULL){
		exit(1);
	}
	char debut[1000];
	fgets(debut,999,f);
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &b, &c, &d, &type, &g, &genre, &naissance, &j) == 9){//parcours le fichier jusqu'a la fin
		if (liste == NULL){ //si la liste chainee n'existe pas on la cree et on incremente l'infoAge correspondant
			InfoAge a=creerInfoAge(annee,naissance);
			liste = creationChainon(a);
			liste->elmt=incrementerInfoAge(creerInfoAge(annee,naissance),type,genre);
			
		}
	else{
		if(liste->elmt.age>annee-naissance){//si le chainon a rajouter est avant le premier chainon on le creer on l'insert au debut et on l'incremente
			Chainon *n= creationChainon(creerInfoAge(annee,naissance));
			n->elmt=incrementerInfoAge(creerInfoAge(annee,naissance),type,genre);
			n->suivant= liste;
			liste=n;
		}
		else{//sinon on parcours la liste
		Chainon *p1=liste;
			while ((p1->suivant !=NULL) && (p1->suivant->elmt.age < annee-naissance)){//parcours la liste chainee pour trouver l'age
				p1=p1->suivant;
			}
			if (p1->suivant!=NULL && p1->suivant->elmt.age==annee-naissance){//si l'age existe deja on l'incremente
				p1->suivant->elmt=incrementerInfoAge(p1->suivant->elmt,type,genre);
			}
			else{ //sinon on creer un nouveau chainon et on l'insert
				Chainon *n=creationChainon(creerInfoAge(annee,naissance));
				if (p1->suivant==NULL){//si c'est le plus grand chainon on l'ajoute a la fin
					p1->suivant=n;
				}
				else{//sinon on l'ajoute au milieu
					n->suivant=p1->suivant;
					p1->suivant=n;
				}
				n->elmt=incrementerInfoAge(creerInfoAge(annee,naissance),type,genre);//et on l'incremente
			}
		}
	}
	printf(" \n-------------------\n");
	afficheListe(liste);
	printf(" \n-------------------\n");
	
	//scanf("%d",&test);
	}
	return liste;
}




void affichage(Chainon *pliste){
	int type;
	int genre;
	int filtre_type;
	int filtre_genre;
	do{
		printf("Tapez 1 pour mettre un filtre sur le genre, 2 sinon");
		filtre_age=verifint();
	}while (filtre_genre != 1 && filtre_genre != 2 );
	if (filtre_age==1){
		do{
			printf("Tapez 1 pour les hommes, 2 pour les femmes ,3 pour les non renseignes");
			genre=verifint();
		}while (genre != 1 && genre != 2  && genre !=3);
	}
	do{
		printf("Tapez 1 pour mettre un filtre sur le type de personne, 2 sinon");
		filtre_age=verifint();
	}while (filtre_age != 1 && filtre_age != 2 );
	if (filtre_age==1){
		do{
			printf("Tapez 1 pour les conducteurs, 2 pour les passagers ,3 pour les pietons");
			genre=verifint();
		}while (genre != 1 && genre != 2  && genre !=3);
	}
	Chainon *p1=pliste;
}

void afficheListe(Chainon *pliste){
    Chainon *p1=pliste;
    while(p1!=NULL){
		printf("\nPour les personne de %d ans : \n il ya %d homme \n il ya %d femme \n il ya %d genre inconnu\n \n", p1->elmt.age, p1->elmt.nb_homme, p1->elmt.nb_femme, p1->elmt.nb_genre_inconnu);
        printf("il ya %d conducteur \n il ya %d passager \n il ya %d pietont \n \n", p1->elmt.nb_conducteur, p1->elmt.nb_passager, p1->elmt.nb_pieton);
        p1=p1->suivant;
    }
}




/**
A SUPPRIMER
Fonction main temporaire pour tester le code.
**/
int main(){
	Chainon *pliste=NULL;
	pliste=remplirListe(pliste);
	//afficheListe(pliste);
	//FILE *f=fopen("fichier_test.txt", "r");
	//fclose(f);
	return 0;
}
