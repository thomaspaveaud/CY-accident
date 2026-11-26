#include "age_data.h"

/**
Crée un nouveau chaînon à partir d'une structure InfoAge.
Paramètres: info (une structure InfoAge)
**/
Chainon * creationChainon(InfoAge info){
	Chainon *n = malloc(sizeof(Chainon));
	if (n == NULL){
		exit(1);
	}
	n->elmt = info;
	n->suivant = NULL;
	return n;
}

/**
Insert un nouveau chaînon au début d'une liste dynamique.
Paramètres: info (une structure InfoAge), p1 (un pointeur vers un chaînon)
**/
Chainon * insertDebut(InfoAge info, Chainon *p1){
    Chainon *n = creationChainon(info);
    n->suivant = p1;
    p1 = n;
    return p1;
}

/**
Crée une structure InfoAge et la retourne, avec l'âge initialisé et le reste des variables à 0.
Paramètres: annee_actuelle et annee_de_naissance (avec lesquelles on calcule l'âge)
**/
InfoAge CreerInfoAge(int annee_actuelle,int annee_de_naissance){
	InfoAge info;
	info.age = annee_actuelle - annee_de_naissance;
	info.nb_femme = 0;
	info.nb_homme = 0;
	info.nb_genre_inconnu = 0;
	info.nb_pieton = 0;
	info.nb_passager = 0;
	info.nb_conducteur = 0;
	return info;
}

/**
Incrémente une structure InfoAge avec le genre et le type de personne, puis la retourne.
Paramètres: info, type, genre
**/
InfoAge IncrementerInfoAge(InfoAge info, int type, int genre){
	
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

Chainon* insertInfoAge(int anne, int naissance, Chainon *liste){
	Chainon *n=creationChainon(CreerInfoAge(annee,naissance));
	Chainon *p1=liste;
	Chainon *p=liste;
	while (p1->suivant!=NULL && p1->suivant->elmt->age < n->elmt->age){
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
	
/**
Lit le fichier, remplit la liste fournie avec les données et la renvoie.
Paramètres: liste (la liste dynamique qu'on va remplir)
**/
Chainon * remplirListe(Chainon * liste){

	// ***** Initialisation des variables *****
	
	int annee,b,c,d,type,g,genre,naissance,j; 
	Chainon *p=liste;

	// *****Lecture du fichier et enregistrement des données dans la liste *****
	
	File *f=fopen("fichier_test.txt", "r");
	char debut[1000]
	fgets(debut,999,f);
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d,%d,%d", &annee, &b, &c, &d, &type; &g; &genre; &naissance; &j) == 9){
		if (liste == NULL){ //si la liste chainée n'existe pas on la crée
			InfoAge a;
			liste = creationChainon(a);
		}

		// On parcours la liste pour voir si l'age est déja dedans
		while(p!=NULL){
			if(p->elmt->age == annee - naissance){ //si l'age est deja dans la liste on incremente InfoAge
				IncrementerInfoAge(p->elmt, type, genre);
			}
			p = p->suivant;
		}
		// A FAIRE : creer un chainon et l'inserer au bonne endroit dans la liste chainée
		
		insertInfoAge(annee,naissance,liste);
		
	}
	return liste;
}

void afficheListe(Chainon *pliste){
    Chainon *p1=pliste;
    while(p1!=NULL){
		printf("\nPour les personne de %d ans : \n il ya %d homme \n il ya %d femme \n il ya %d genre inconnu\n \n", p1->infoage.age, p1->infoage.nb_homme, p1->infoage.nb_femme, p1->infoage.nb_genre_inconnu);
        printf("il ya %d conducteur \n il ya %d passager \n il ya %d pietont \n \n", p1->infoage.nb_conducteur, p1->infoage.nb_passager, p1->infoage.pietont);
        p1=p1->suivant;
    }
}

/**
!!! Déjà créée dans YEAR_DATA.c, l'importer pour ne pas avoir à la définir 2 fois
**/
int max2int(int a,int b){
	if(a>b){
		return a;
	}
	else{
		return b;
	}
}

int nb_type_personne(chainon *,int annee){
	int total;
	
	return total;
}

/**
A SUPPRIMER
Fonction main temporaire pour tester le code.
**/
int main(){
	File *f=fopen("fichier_test.txt", "r");
	fclose(f);
	return 0;
}
