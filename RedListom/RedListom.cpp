/* RedListom.c */
#include <stdlib.h>
#include <stdio.h>

/***** IMPLEMENTACIJA REDA LISTOM **************/

typedef struct cvor {
	int element;
	struct cvor* sljed;
} Cvor;

typedef struct {
	Cvor* ulaz;    // zadnji element (ovdje dodajemo)
	Cvor* izlaz;   // prvi element (odavde skidamo)
} Red;

void init_red(Red* red) {
	red->ulaz = NULL;
	red->izlaz = NULL;
}

// dodaje element na kraj reda
// vraca 1 ako je uspjelo, inace 0 (nema memorije)
int dodaj(int element, Red* red) {
	Cvor* novi = (Cvor*)malloc(sizeof(Cvor));
	if (novi == NULL) return 0;

	novi->element = element;
	novi->sljed = NULL;

	if (red->ulaz == NULL) {
		// red je bio prazan, novi cvor je i prvi i zadnji
		red->izlaz = novi;
	}
	else {
		// stari zadnji cvor pokazuje na novi
		red->ulaz->sljed = novi;
	}
	red->ulaz = novi;
	return 1;
}

// skida prvi element iz reda
// vraca 1 ako ima clanova u redu, inace 0
int skini(int* element, Red* red) {
	if (red->izlaz == NULL) return 0;

	Cvor* stari = red->izlaz;
	*element = stari->element;

	red->izlaz = stari->sljed;
	if (red->izlaz == NULL) {
		// skinuli smo zadnji element, red je sada prazan
		red->ulaz = NULL;
	}

	free(stari);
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
