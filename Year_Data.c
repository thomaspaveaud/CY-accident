#include "Year_Data.h"


int max(int a, int b){
	/**
	Renvoie le max entre deux entiers.
	Paramètres: a et b (les deux entiers à comparer)
	**/	
	if (a >= b){
		return a;
	}
	else{
		return b;
	}
}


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


void telecharge_fichier(int tab[20][5]){
	/**
	Telecharge les données du fichier sous la forme d'un tableau.
	Paramètres: tab (un tableau de tableaux d'entiers)
	**/
	int year, b, c, d, e, g, h, i, j;
	for (int k = 0; k<20; k++){
		for (int l = 0; l<5; l++){
			tab[k][l]=0;
		}
	}
	
	FILE *f=fopen("cy_crash_tech_big_shuffled.csv", "r");
	if(f == NULL){
		exit(1);
	}
	char debut[1000];
	fgets(debut, 999, f);
	while(fscanf(f,"%d;%d;%d;%d;%d;%d;%d;%d;%d;", &year,&b,&c,&d,&e,&g,&h,&i,&j)==9){
		tab[year-2005][0] = max(tab[year-2005][0], b);
		switch(g){
			case (1):
				tab[year-2005][1] = tab[year-2005][1]+1;
				break;
			case (2):
				tab[year-2005][2] = tab[year-2005][2]+1;
				break;
			case (3):
				tab[year-2005][3] = tab[year-2005][3]+1;
				break;
			case (4):
				tab[year-2005][4] = tab[year-2005][4]+1;
				break;
		}
	}
	fclose(f);
}


void affiche_tab_annee(int  tab[20][5]){
	/**
	Affiche de manière lisible les informations du tableau trié par année.
	Paramètres: tab (le tableau qui contient les données)
		- tab["année"][0] => nombre d'accidents
		- tab["année"][1] => nombre de personnes indemnes impliquées
		- tab["année"][2] => nombre de personnes mortes impliquées
		- tab["année"][3] => nombre de blessés graves impliqués
		- tab["année"][4] => nombre de blessés légers impliqués
	**/
	int annee_choisie = 0;
	do {
		printf("\nDe quelle année voulez vous afficher les stat (nous disposons des statistiques entre 				 2005 et 2024) : ");
		annee_choisie = verifint();
	} while ( annee_choisie < 2005 || annee_choisie > 2024 );
	printf("\nEn %d il y a eu %d accidents : \nils ont impliqués ;\n - %d indemne👍, \n - %d mort ⚰️ , \n - %d blessé grave🩸, \n - %d blessé leger🤕.\n\n", annee_choisie, tab[annee_choisie-2005][0], tab[annee_choisie-2005][1], tab[annee_choisie-2005][2], tab[annee_choisie-2005][3], tab[annee_choisie-2005][4]);
}


int main(){
	int tab[20][5];
	telecharge_fichier(tab);
	affiche_tab_annee(tab);
	return 0;
}
