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
	
	if (argv[1] = strcmp("YEAR_DATA")){
		printf("\n Bonjour vous venez d'arriver dans le mode 'Year_Data'\n");
		affiche_ascii_art("ascii_art_annee.txt");
		int tab[20][5];
		telecharge_fichier(tab, argv[2]);
		affiche_tab_annee(tab);
	}
	else if (argv[1] = strcmp("AGE_DATA")){
	/* Il faut remplir avec le main qui permet de lancer le mode "AGE_DATA"*/
	
	}
	
	else if (argv[1] = strcmp("CRASH_DATA")){
	/* Il faut remplir avec le main qui permet de lancer le mode "CRASH_DATA"*/
	
	}
	
	printf("\n\n");
	affiche_ascii_art("ascii_art_noel.txt");
	return 0;
}
