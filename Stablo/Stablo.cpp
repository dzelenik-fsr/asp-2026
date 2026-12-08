/* SortiranoStablo.c */
#include <stdlib.h>
#include <stdio.h>

/***** IMPLEMENTACIJA SORTIRANOG BINARNOG STABLA **************/
// Pravilo sortiranog stabla (binarnog stabla pretrazivanja):
//  - svi elementi u LIJEVOM podstablu nekog cvora su MANJI od njega
//  - svi elementi u DESNOM podstablu nekog cvora su VECI ili JEDNAKI njemu

typedef struct cvor {
	int element;
	struct cvor* lijevo;
	struct cvor* desno;
} Cvor;

// stvara novi cvor s danim elementom
// vraca pokazivac na novi cvor ili NULL ako nema memorije
Cvor* novi_cvor(int element) {
	Cvor* novi = (Cvor*)malloc(sizeof(Cvor));
	if (novi == NULL) return NULL;
	novi->element = element;
	novi->lijevo = NULL;
	novi->desno = NULL;
	return novi;
}

// dodaje element u sortirano stablo (rekurzivno)
// vraca (mozda novi) korijen stabla
Cvor* dodaj(int element, Cvor* korijen) {
	// prazno (pod)stablo: novi cvor postaje njegov korijen
	if (korijen == NULL) {
		return novi_cvor(element);
	}

	if (element < korijen->element) {
		// manji ide lijevo
		korijen->lijevo = dodaj(element, korijen->lijevo);
	}
	else {
		// veci ili jednak ide desno
		korijen->desno = dodaj(element, korijen->desno);
	}
	return korijen;
}

// ispisuje stablo sortirano (inorder: lijevo - korijen - desno)
void inorder(Cvor* korijen) {
	if (korijen == NULL) return;
	inorder(korijen->lijevo);
	printf("%d ", korijen->element);
	inorder(korijen->desno);
}

/************* KRAJ IMPLEMENTACIJE STABLA ******************/

// trazi element u stablu
// vraca 1 ako je pronaden, inace 0
int trazi(int element, Cvor* korijen) {
	if (korijen == NULL) return 0;

	if (element == korijen->element) return 1;

	if (element < korijen->element)
		return trazi(element, korijen->lijevo);
	else
		return trazi(element, korijen->desno);
}

int suma(Cvor* korijen) {
	if (korijen == NULL) return 0;
	int l = suma(korijen->lijevo);
	int d = suma(korijen->desno);
	return korijen->element + l + d;
}

// racuna prosjek svih čvorova
// *suma	- suma
// *broj	- broj cvorova (prije poziva postaviti na 0)
// *maxElement  - najveca tezina
// vraca prosjek, ili 0 ako je stablo prazno
float prosjek(struct cvor* korijen, float* suma, int* broj, float* maxelement) {
	if (korijen != NULL) {
		// obradi trenutni cvor
		if (*broj == 0 || korijen->element > *maxelement) {
			*maxelement = korijen->element;
		}
		*suma += korijen->element;
		(*broj)++;

		// obradi lijevo i desno podstablo
		prosjek(korijen->lijevo, suma, broj, maxelement);
		prosjek(korijen->desno, suma, broj, maxelement);
	}

	if (*broj == 0) return 0;
	return *suma / *broj;
}

int main() {
	Cvor* korijen = NULL;   // prazno stablo

	int brojevi[] = { 50, 30, 70, 20, 40, 60, 80, 35 };
	int n = sizeof(brojevi) / sizeof(brojevi[0]);

	for (int i = 0; i < n; i++) {
		korijen = dodaj(brojevi[i], korijen);
	}

	printf("Sortirano (inorder): ");
	inorder(korijen);
	printf("\n\n");


	printf("Trazi 40: %s\n", trazi(40, korijen) ? "pronaden" : "nije pronaden");
	printf("Trazi 45: %s\n", trazi(45, korijen) ? "pronaden" : "nije pronaden");

	printf("Suma je %d", suma(korijen));

	float suma = 0;        // obavezno 0
	int broj = 0;          // obavezno 0
	float maxelement = 0;

	float p = prosjek(korijen, &suma, &broj, &maxelement);

	printf("\n\nBroj cvorova: %d\n", broj);			
	printf("Suma: %.2f\n", suma);					
	printf("Prosjek: %.2f\n", p);					
	printf("Najveci element: %.2f\n", maxelement);

	return 0;
}