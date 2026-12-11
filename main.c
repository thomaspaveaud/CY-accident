#include "Year_Data.h"
#include "age_data.h"
#include "crash_data.h"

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
		while(continuer==1){
			Chainon *pliste=NULL;
			pliste=remplirListe(pliste);
			printf(" \n-------------------\n");
			filtre(pliste);
			printf(" \n-------------------\n");
			libererListe(pliste);
	    		do {//demande si l'utilisateur veut continuer
				printf("Voulez vous continuer? \n Taper 1 pour oui ou 0 pour non\n");
				continuer = verifint();
			} while (continuer!=0 && continuer!=1);
		}
	}
	
	else if (0 == strcmp(argv[1],"CRASH_DATA")){
		FILE* fichier = fopen(argv[2], "r");
    		if (fichier == NULL) {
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
	
	
	printf("\n\n");
	affiche_ascii_art("ascii_art_noel.txt");
	return 0;
}
