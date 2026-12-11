#include "Year_Data.h"

void affiche_ascii_art(char * nom_fichier){
	/*Cet fonction permet d'affiche les ASCII ART*/
	
	FILE *fichier = fopen(nom_fichier, "r");

    int caractere;
    if (fichier == NULL) {
    printf("erreur ouverture \n");
        exit(1);
    }
    caractere = fgetc(fichier);
    
	while (caractere != EOF) {
        printf("%c", caractere);
        caractere = fgetc(fichier);
    }
    fclose(fichier);
}





int main(int argc, char *argv[]){
	char * nom_fich = "ascii_art_gen.txt";
	affiche_ascii_art(nom_fich);
	if (argc != 3){
		printf("\nIl n'y a pas le bon nombre d'argument : ERREUR\n");
		exit(5);
	}
	
	if (0 == strcmp(argv[1], "YEAR_DATA")){
		int tab[20][5];
		int choix = 0;
		printf("\n Bonjour vous venez d'arriver dans le mode 'YEAR_DATA'\n");
		affiche_ascii_art("ascii_art_annee.txt");
		lecture_fichier(tab, argv[2]);
		do { 
			affiche_tab_annee(tab);
			do {
				printf("\nTapez '1' pour afficher les statistiques d'une autre année.\n"); 
				printf("Tapez '2' pour quitter le mode 'YEAR_DATA'\n");
				choix = verifint();
			}while (choix != 1 && choix != 2 );
		}while(choix == 1);	
	}
	
	
	
	else if (0 == strcmp(argv[1],"AGE_DATA")){
		Chainon *pliste=NULL;
		pliste=remplirListe(pliste, argv[2]);
		printf(" \n-------------------\n");
		filtre(pliste);
		printf(" \n-------------------\n");
		libererListe(pliste);
		pliste=NULL;
	}
	
	else if (0 == strcmp(argv[1],"CRASH_DATA")){
	/* Il faut remplir avec le main qui permet de lancer le mode "CRASH_DATA"*/
	
	}
	
	printf("\n\n");
	affiche_ascii_art("ascii_art_noel.txt");
	return 0;
}
