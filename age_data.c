#include "stockage.h"

Chainon * creationChainon(InfoAge a){//cree un chainon
	Chainon *n=malloc(sizeof(Chainon));
	if(n==NULL){
		exit(1);
	}
	n->elmt=a;
	n->suivant=NULL;
	return n;
}

Chainon * insertDebut(InfoAge a, Chainon *p1){//insert un chainon au debut
    Chainon *n= creationChainon (a);
    n->suivant= p1;
    p1=n;
    return p1;
}

InfoAge CreerInfoAge(int annee,int naissance){
//creer un InfoAge avec un age et le reste initialisé à 0
	InfoAge info;
	info.age=annee-naissance;
	info.nb_femme=0;
	info.nb_homme=0;
	info.nb_autre=0;
	info.nb_pieton=0;
	info.nb_passager=0;
	info.nb_conducteur=0;
	return info;
}

InfoAge IncrementerInfoAge(InfoAge * info,int type,int genre){//incremente le chainon avec le genre et le type de personne
	switch(type){//incremente le type
		case (1):
		info.nb_conducteur++;
		break;
	case (2):
		tinfo.nb_passager++;
		break;
	case (3):
		info.nb_pieton++;
		break;
	}
	switch(genre){//incremente le genre
		case (1):
		info.nb_homme++;
		break;
	case (2):
		info.nb_femme++;
		break;
	default:
		info.nb_autre++;
		break;
	}
	return info;
}
	

Chainon * remplirListe(Chainon * liste){
	int annee,b,c,d,type,g,genre,naissance,j; //cree des variable pour enregistrer les valeurs du fichier
	Chainon *p=liste;
	File *f=fopen("fichier_test.txt", "r");
	char debut[1000]
	fgets(debut,999,f);
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d,%d,%d",&annee,&b,&c,&d,&type;&g;&genre;&naissance;&j)==9){//on enregistre les valeurs du fichier
		if (liste == NULL){//si la liste chainée n'existe pas on la créer
			InfoAge a;
			creationChainon(a);
		}
		while(p!=NULL){//parcours la liste pour voir si l'age est déja dedans
			if(p->elmt->age==annee-naissance){//si l'age est deja dans la liste incremente infoage
				IncrementerInfoAge(p->elmt,type,genre);
			}
			p=p->suivant;
		}
		//a faire: creer un chainon et l'inserer au bonne endroit dans la liste chainée
		
	}
	return liste;
}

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


int main(){
	File *f=fopen("fichier_test.txt", "r");
	fclose(f);
	return 0;
}
