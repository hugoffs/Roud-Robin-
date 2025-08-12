#include <stdio.h>
#include <stdbool.h>
#include <time.h>      // Para clock()
#include <windows.h>   // Para Sleep()

typedef struct processos processos;

struct processos {
    int id; //dentificador único do processo.
    int tempo_execucao; //tempo total que o processo precisa para ser concluído.
    bool terminou; // indica se o processo já foi concluído (1 para sim, 0 para não).
};


processos inicializar_os_processos( struct processos *p,  int id , int tempo_execucao) {
    p->id = id;
    p->tempo_execucao = tempo_execucao;
    p->terminou = false;
    return *p;
}

void Roud_robin( processos *processos, int quantum)
{
    // Logica do algoritmo Round Robin
}

int main() {
    /*
        1.  Criação do vetor de processos (8)
        2.  Inicialize os processos com valores de tempo de execução variados.
        3.  Defina um valor de quantum.
        4.  Chame a função que executa o escalonamento Round Robin.
    */


    processos processos[8];
    // Inicializando os processos com tempos de execução variados
    for (int i = 0; i < 8; i++) {
        inicializar_os_processos(&processos[i], i + 1, (i + 1) * 100);
        printf("Processo %d inicializado com tempo de execução %d ms\n", processos[i].id, processos[i].tempo_execucao);
    }
    
    int quantum = 200; 
    Roud_robin(processos, quantum);

    return 0;
}
