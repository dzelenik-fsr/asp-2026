// ElementarnaRekurzija.c
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>

void f(int i) {
	int v[100];
	if (i > 22)
		return;
	printf("\n%d", i);
	f(i+1);
	return;
}
int main(void) {
	f(1);
	return 0;
}
