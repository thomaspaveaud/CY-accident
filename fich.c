#include "fich.h"

int max (int a, int b){
	if (a >= b){
		return a;
	}
	else{
		return b;
	}
}

void affiche_tab(int  tab[20][5]){
	for (int i= 0; i<20; i++){
		printf("\n En %d il y a eu %d accident : \nils on impliqué ; %d indemne, %d mort, %d blessé grave et %d blessé leger.\n", i+2005, tab[i][0], tab[i][1], tab[i][2], tab[i][3], tab[i][4]);
	}
}



int main(){
	int year, b, c, d, e, g, h, i, j;
	int tab[20][5];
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
	
	affiche_tab(tab);
	
	
	
	return 0;
}



