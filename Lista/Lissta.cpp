#include <stdio.h>
#include <stdlib.h>

struct cv {
	int element;
	struct cv* sljed;
};
typedef struct cv cvor;

cvor* dodaj(cvor **glava, int element) {
	cvor* novi = (cvor*)malloc(sizeof(cvor));
	if (novi == NULL) {
		return 0;
	}
	novi->element = element;
	novi->sljed = NULL;

	if(glava == NULL)
		return novi;

	cvor* pom = *glava;
	while (pom->sljed != NULL)
		pom = pom->sljed;

	pom->sljed = novi;

	return novi;
}

int dodajIza(cvor* glava, int element, int vrijednost) {
	cvor* novi = (cvor *)malloc(sizeof(cvor));
	if (novi == NULL)
		return 0;
	novi->element = vrijednost;
	novi->sljed = NULL;

	cvor* pom = glava;
	while (pom != NULL) {
		if (pom->element == element) {
			novi->sljed = pom->sljed;
			pom->sljed = novi;
			return 1;
		}
		pom = pom->sljed;
	}

	return 0;
}

int izbrisiIza2(cvor* glava, int element) {

	cvor* pom = glava;
	cvor* trazeni = NULL;

	while (pom != NULL) {
		if (pom->element == element) {
			trazeni = pom->sljed;
			if (trazeni == NULL)
				return 0;
			pom->sljed = trazeni->sljed;
			free(trazeni);
			return 1;
		}
		pom = pom->sljed;
	}

	return 0;
}

int izbrisiIza(cvor* glava, int element) {
	cvor* pom = glava;
	cvor* temp;
	while (pom != NULL) {
		if (pom->element == element) {
			temp = pom->sljed;
			if (temp != NULL) {
				pom->sljed = temp->sljed;
				free(temp);
				return 1;
			}
		}
		pom = pom->sljed;
	}
	return 0;
}

int velicina(cvor* glava) {
	int br = 0;
	while (glava != NULL) {
		br++;
		glava = glava->sljed;
	}
	return br;
}

int zbrojElemenata(cvor* glava) {
	int br = 0;
	while (glava != NULL) {
		br += glava->element;
		glava = glava->sljed;
	}
	return br;
}

void print(cvor* glava) {
	while (glava != NULL) {
		printf("\n%d", glava->element);
		glava = glava->sljed;
	}
}

cvor* vratiPrvi(cvor* glava) {
	return glava;
}

cvor* vratiZadnji(cvor* glava) {
	if (glava == NULL)
		return NULL;

	while (glava->sljed != NULL) {
		glava = glava->sljed;
	}
	return glava;
}

int main() {
	cvor* glava = NULL;

	dodaj(&glava, 10);
	dodaj(glava, 20);
	dodaj(glava, 30);
	dodaj(glava, 40);
	dodajIza(glava, 20, 25);
	izbrisiIza(glava, 30);

	int br = velicina(glava);
	printf("Velicina: %d", br);

	print(glava);
	return 0;
}