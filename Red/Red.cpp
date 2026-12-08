/* RedPoljem.c */
#include <stdlib.h>
#include <stdio.h>

/***** IMPLEMENTACIJA REDA POLJEM **************/

#define MAXRED 10

typedef struct {
	int polje[MAXRED];
	int ulaz, izlaz;
} Red;

void init_red(Red* red) {
	red->ulaz = 0; 
	red->izlaz = 0;
}

// dodaje element u red
// vraca 1 ako ima mjesta u redu, inace 0
int dodaj(int element, Red* red) {
	if (((red->ulaz + 1) % MAXRED) == red->izlaz) return 0;
	red->ulaz++;
	red->ulaz %= MAXRED;
	red->polje[red->ulaz] = element;
	return 1;
}
// logicki uklanja element iz polja red od max n clanova
// vraca 1 ako ima clanova u redu, inace 0
int skini(int* element, Red* red) {
	if (red->ulaz == red->izlaz) return 0;
	red->izlaz++;
	red->izlaz %= MAXRED;
	*element = red->polje[red->izlaz];
	return 1;
}

/************* KRAJ IMPLEMENTACIJE REDA ******************/


// ispisuje red koristeci samo operacije dodaj i skini
// red nakon ispisa ostaje isti
void ispis(Red* red) {
	Red pomocni;
	int element;

	init_red(&pomocni);

	if (red->ulaz == red->izlaz) {
		printf("Red je prazan.\n");
		return;
	}

	printf("Red: ");

	// 1) skidamo jedan po jedan element, ispisujemo ga i spremamo u pomocni red
	while (skini(&element, red)) {
		printf("%d ", element);
		dodaj(element, &pomocni);
	}

	// 2) vracamo sve elemente iz pomocnog reda natrag u originalni red
	while (skini(&element, &pomocni)) {
		dodaj(element, red);
	}

	printf("\n");
}

// vraca prvi element reda bez uklanjanja (koristi samo dodaj i skini)
// vraca 1 ako ima clanova u redu, inace 0
int zaviri(int* element, Red* red) {
	Red pomocni;
	int x;

	init_red(&pomocni);

	// ako je red prazan, nema se sto zaviriti
	if (!skini(element, red)) return 0;

	// prvi element smo procitali, spremamo ga u pomocni red
	dodaj(*element, &pomocni);

	// prebacujemo ostatak reda u pomocni red
	while (skini(&x, red)) {
		dodaj(x, &pomocni);
	}

	// vracamo sve natrag u originalni red (isti redoslijed)
	while (skini(&x, &pomocni)) {
		dodaj(x, red);
	}

	return 1;
}

// vraca broj elemenata u redu (koristi samo dodaj i skini)
// red nakon poziva ostaje isti
int velicina(Red* red) {
	Red pomocni;
	int x;
	int brojac = 0;

	init_red(&pomocni);

	// skidamo sve elemente, brojimo ih i spremamo u pomocni red
	while (skini(&x, red)) {
		brojac++;
		dodaj(x, &pomocni);
	}

	// vracamo sve natrag u originalni red
	while (skini(&x, &pomocni)) {
		dodaj(x, red);
	}

	return brojac;
}

// prazni red (uklanja sve elemente) koristeci skini
// vraca broj uklonjenih elemenata
int prazni(Red* red) {
	int x;
	int brojac = 0;

	while (skini(&x, red)) {
		brojac++;
	}

	return brojac;
}

int main() {
	Red red;
	init_red(&red);

	dodaj(4, &red);
	dodaj(5, &red);
	dodaj(6, &red);

	int prvi;
	zaviri(&prvi, &red);
	printf("\nPrvi je %d\n", prvi);

	printf("Broj elemenata: %d\n", velicina(&red));   // Broj elemenata: 3
	
	ispis(&red);

	prazni(&red);

	ispis(&red);
	
}
