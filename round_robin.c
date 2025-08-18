#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef enum estado{
    Novo,
    Pronto,
    Execultado,
    Suspendido,
    Finalizado
} estado; 


typedef struct processos {
    int id; //dentificador único do processo.
    int tempo_execucao; //tempo total que o processo precisa para ser concluído.
    estado terminou; // indica se o processo já foi concluído (1 para sim, 0 para não).
} processos ;


processos inicializar_os_processos( struct processos *p,  int id , int tempo_execucao) {
    p->id = id;
    p->tempo_execucao = tempo_execucao;
    p->terminou = Novo;
    return *p;
}

// função para printar o estados 
const char* getEstado(estado e)
{
    switch (e)
    {
    case Novo: return "Novo";
    case Pronto: return "Pronto";
    case Execultado: return "Execultado";
    case Suspendido: return "Suspendido";
    case Finalizado: return "Finalizado";
    default: return "Desconhecido";
    }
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
        if (processos[i].terminou == Suspendido){
            processos[i].terminou = Pronto;
            printf("Estado atual: %s, do Processo: %d\n", getEstado(processos[i].terminou ),processos[i].id);
        }

        if (processos[i].terminou != Finalizado)
        {
            processos[i].terminou = Execultado;
            printf("Estado atual: %s, do Processo: %d\n", getEstado(processos[i].terminou ),processos[i].id);

            for (int j = 0; j< quantum && processos[i].tempo_execucao > 0; j++)
            {
                processos[i].tempo_execucao -=1; // diminuição do tempo de execução 
                if (processos[i].tempo_execucao == 0)
                {
                    processos[i].terminou = Finalizado ; // marca o processo como concluído
                    printf("Estado atual: %s, do Processo: %d\n", getEstado(processos[i].terminou ),processos[i].id);
                    concluido ++; break;
                }

            }
            printf("\n\n-----------------------\n\n");
            if (processos[i].terminou != Finalizado)
            {
                processos[i].terminou = Suspendido;
                printf("Estado atual: %s, do Processo: %d\n", getEstado(processos[i].terminou ),processos[i].id);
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
        printf("Processo %d inicializado com tempo de execucao %d ms,  Estado Atual: %s\n", processos[i].id, processos[i].tempo_execucao, getEstado(processos[i].terminou));
    }
    printf("----------------------------------------------------\n");
    int quantum = 2;
    
    // passagem do processo para Pronto
    for (int i = 0; i < tamanho; i++)
    {
        processos[i].terminou  = Pronto;
        printf("Estado atual: %s, do Processo: %d\n", getEstado(processos[i].terminou ),processos[i].id);
    }

    Round_robin(processos, quantum, tamanho);



    return 0;
}