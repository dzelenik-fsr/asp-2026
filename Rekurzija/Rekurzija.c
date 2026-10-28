#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXA 10


// ispis polja
void ispisi(int A[], int n) {
	int i;
	printf("\n");
	for (i = 0; i < n; i++) printf(" A[%d]",i);
	printf("\n");
	for (i = 0; i < n; i++) printf("%5d", A[i]);
	printf("\n");
}

// Rekurzivno trazenje indeksa clana u polju
int trazi (int A[], int x, int n, int i) {
	if (i >= n)
		return -1;					
	if (A[i] == x)
		return i;		
	return trazi (A, x, n, i+1);	
}

// Rekurzivno trazenje indeksa clana u polju s ogranicivacem
int trazi1 (int A[], int x, int i){
	if(A[i] == x)
		return i;			
	return trazi1 (A, x, i+1);	
}

// Nerekurzivno trazenje najveceg clana polja
int maxclan (int A[], int n) {
  int i, imax;
  imax = 0;	// uzmimo da je prvi najveci
  for (i = 1; i < n; i++) {		// provjerava ostale
    if (A[i] > A[imax])	{	// i-ti je veci
		  imax = i;		// zapamti mu indeks
		  printf (" => novi imax=%d", imax);
	  }
	  printf ("\n");
  }
  return A[imax];	// vrati vrijednost najveceg clana
}

// Rekurzivno trazenje najveceg clana polja
int maxclanr (int A[], int i, int n) {
	int imax;
	if (i >= n-1)
		return n-1;
	imax = maxclanr (A, i + 1, n);
	if (A[i] > A[imax])
		return i;
	return imax;
}

// Primjer neispravne rekurzije
int los (int n, int *dubina) {
	int r;
	(*dubina)++;
 	printf ("n = %d, dubina rekurzije = %d\n", n, *dubina);
	if (n == 0)
		r = 0;
	else
		r = los (n / 3 + 1, dubina) + n - 1;
  return r;
}

int main() {
	int A[MAXA], x, i, n, dubina;
	FILE* fi;

	fi = fopen("UlazZaTrazenje.txt", "r");
	if (!fi) return 1;

	n = 0;
	while (n < MAXA - 1 && fscanf(fi, "%d", &A[n]) != EOF)
		n++;
	fclose(fi);

	ispisi(A, n);

	printf("Upisite vrijednost za x =");
	(void)scanf("%d", &x);
	printf("\nRekurzivno trazenje indeksa clana\n");

	if ((i = trazi(A, x, n, 0)) < 0)
		printf("Vrijednost %d ne postoji u polju\n", x);
	else
		printf("A [%d] = %d\n", i, A[i]);

	printf("\nRekurzivno trazenje ... s ogranicivacem\n");
	A[n] = x;  // postavljanje ogranicivaca
	ispisi(A, n + 1);
	if ((i = trazi1(A, x, 0)) == n)
		printf("Vrijednost %d ne postoji u polju", x);
	else
		printf("A [%d] = %d\n", i, A[i]);

	ispisi(A, n);

	printf("\nNerekurzivno trazenje najveceg...\n");
	maxclan(A, n);

	printf("\nPozivam neispravnu rekurziju\n");
	while (1) {
		dubina = 0;
		printf("Upisite vrijednost za n =");	// primjer: n=4
		(void)scanf("%d", &n);
		i = los(n, &dubina);
		printf("\ni = %d", i);
	}
}
