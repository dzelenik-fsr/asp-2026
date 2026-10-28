#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int pot(int x, int y) {
    if (y <= 0)
        return  1;
    return x * pot(x, y - 1);
}

int main() {
    int x, y, rez;
    while (1) {
        printf("Upisite cijeli broj za bazu i nenegativni cijeli broj za eksponent>");
        scanf("%d %d", &x, &y);
        if (y < 0) break;
        rez = pot(x, y);
        printf("%d na potenciju %d = %d\n", x, y, rez);
    }
    printf("\nNegativni eksponent\n");
    return 0;
}
