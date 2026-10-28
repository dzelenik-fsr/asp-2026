#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

// Rekurzivno rješenje
// a(0) = a0
// a(n) = a(n - 1) + d
int aniz(int a0, int d, int n) {
	if (n == 0)
		return a0;
	else
		return d + aniz(a0, d, n - 1);
}

// Bez rekurzije
// a(n) = a0 + n * d
int aniz2(int a1, int d, int n) {
	return a1 + n * d;
}

int main() {
	int a0, d, n, nclan;

	while (1) {
		printf("\nUpisite nulti clan, diferenciju i indeks zadanog clana >");
		(void)scanf("%d %d %d", &a0, &d, &n);
		
		if (n < 0)
			break;
		
		nclan = aniz(a0, d, n);
		printf("\n %d. clan aritmetickog niza (rekurzija), s nultim clanom %d i diferencijom %d: %d \n", n, a0, d, nclan);
		
		int nclan2 = aniz2(a0, d, n);
		printf("\n %d. clan aritmetickog niza (bez rekurzije), s nultim clanom %d i diferencijom %d: %d \n", n, a0, d, nclan2);
	}
	printf("\nNegativni indeks clana %d\n", n);
	return 0;
}
