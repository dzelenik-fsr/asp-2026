#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void rotiraj(int duljina, char* niz) {
    char sacuvaj;
    sacuvaj = *niz;
    while (--duljina) {
        *niz = *(niz + 1);
        ++niz;
    }
    *niz = sacuvaj;
}

void permutiraj(int duljina, char* niz, unsigned dubina) {
    if (duljina == 0) {
        printf("\n# %s\t", niz - dubina);
    }
    else {
        for (int brojac = duljina; brojac > 0; --brojac) {
            permutiraj(duljina - 1, niz + 1, dubina + 1);
            rotiraj(duljina, niz);
        }
    }
}

int main() {
    char izvorno[30];
    printf("Upisite rijec:\n");
    gets_s(izvorno, sizeof(izvorno));
    printf("\nPermutiram rijec \"%s\"\n", izvorno);
    permutiraj((int)strlen(izvorno), izvorno, 0);
    return EXIT_SUCCESS;
}
