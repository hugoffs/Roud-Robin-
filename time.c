#include <stdio.h>
#include <time.h>      // Para clock()
#include <windows.h>   // Para Sleep()

int main() {
    clock_t inicio, fim;
    double tempo_gasto;

    inicio = clock();

    // Pausa 1 segundo (1000 ms)
    Sleep(1000);

    fim = clock();

    tempo_gasto = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("Tempo de execucao: %.3f segundos\n", tempo_gasto);

    return 0;
}