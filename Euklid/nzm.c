#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>

// NZM Rekurzivno
int nzm(int a, int b) {
	printf("nzm(%d,%d) = ", a, b);
	if (b == 0) {
		printf("%d\n", a);
		return a;
	}
	// ostali pozivi prosljedjuju isti rezultat 
	return nzm(b, a % b);
}

int main(void) {
	int a, b;

	while (1) {
		printf("Upisite 2 cijela nenegativna broja >");
		(void)scanf("%d %d", &a, &b); // primjer: 22 8
		if ((a < 0 || b < 0) || (a == 0 && b == 0)) {
			printf("Gotovo!\n");
			break;
		}
		else {
			printf("Najveca zajednicka mjera brojeva %d i %d je:\n\n", a, b);
			printf("Rekurzivno           : %d\n\n", nzm(a, b));
		}
	}
	return 0;
}
