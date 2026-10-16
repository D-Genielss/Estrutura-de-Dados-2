#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

int particiona(int *V, int inicio, int final) {
    int esq, dir, pivo, aux;
    esq = inicio;
    dir = final;
    pivo = V[inicio];

    while (esq < dir) {
        while (esq <= final && V[esq] <= pivo)
            esq++;

        while (dir >= 0 && V[dir] > pivo)
            dir--;

        if (esq < dir) {
            aux = V[esq];
            V[esq] = V[dir];
            V[dir] = aux;
        }
    }

    V[inicio] = V[dir];
    V[dir] = pivo;
    return dir;
}

void quick_sort(int *V, int inicio, int final) {
    if (inicio < final) {
        int pos = particiona(V, inicio, final);
        quick_sort(V, inicio, pos - 1);
        quick_sort(V, pos + 1, final);
    }
}

int main() {
    int vetorX[10] = {31, 42, 56, 2, 99, 110, 9, 51, 62, 87};
    int n = 10;

    printf("Antes : ");
    for (int i = 0; i < n; i++) {
        printf("%d ", vetorX[i]);
    }
    printf("\n");

    quick_sort(vetorX, 0, n - 1);

    printf("Depois : ");
    for (int i = 0; i < n; i++) {
        printf("%d ", vetorX[i]);
    }
    printf("\n");

    return 0;
}
