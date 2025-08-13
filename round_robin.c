#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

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

void Round_robin( processos *processos, int quantum, int tamanho)
{
    // Logica do algoritmo Round Robin
    /*
        1. Um quantum de tempo fixo definido pelo programador.
        2. A cada ciclo, execute cada processo pelo tempo do quantum ou pelo tempo restante, oque for menor.
        3. Ao final de cada execução parcial, subtraia o tempo gasto do tempo_execucao do processo.
        4. Caso o tempo restante seja igual a zero, marque o processo como terminou.
        5. Continue o ciclo até que todos os processos estejam concluídos
    */
    int i = 0, concluido = 0;
    printf("\n--- Iniciando Round Robin ---\n");

    while (concluido < tamanho)
    {
        if (!processos[i].terminou)
        {
            for (int j = 0; j< quantum && processos[i].tempo_execucao > 0; j++)
            {
                processos[i].tempo_execucao -=1; // diminuição do tempo de execução 
                if (processos[i].tempo_execucao == 0)
                {
                    processos[i].terminou = true; // marca o processo como concluído
                    printf("Processo %d concluido\n", processos[i].id);
                    concluido ++; break;
                }
            }
        }
        i = (i + 1) % tamanho;
    }
    printf("\nTodos os processos foram concluidos!\n");
}

int main() {
    /*
        1.  Criação do vetor de processos (8)
        2.  Inicialize os processos com valores de tempo de execução variados.
        3.  Defina um valor de quantum.
        4.  Chame a função que executa o escalonamento Round Robin.
    */
    processos processos[8];
    int tamanho = sizeof(processos) / sizeof(processos[0]);
    // Inicializando os processos com tempos de execução variados
    printf("\n----------------------------------------------------\n");
    for (int i = 0; i < 8; i++) {
        
        int num_aleatorio =  (rand() % 10) + 1; // Gera um número aleatório entre 1 e 10

        inicializar_os_processos(&processos[i], i + 1, num_aleatorio);
        printf("Processo %d inicializado com tempo de execucao %d ms\n", processos[i].id, processos[i].tempo_execucao);
    }
    printf("----------------------------------------------------\n");
    int quantum = 2;
    Round_robin(processos, quantum, tamanho);

    return 0;
}
