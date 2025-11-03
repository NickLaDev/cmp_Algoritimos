/*
  TAREFA NOTA-1 – InsertionSort x QuickSort (ordem decrescente)
  Autor: Nicolas Laredo Alves de Araujo – RA 24001613
         Bernardo Atadia - RA 24003650

  - N = 10000
  - 2 execuções por cenário (Aleatório e Crescente)
  - InsertionSort (decrescente) e QuickSort com pivôs LI, LS e MEIO
  - Tempo medido dentro das funções de ordenação
  - Resumo com melhor, pior, média, desvio e mediana
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ===================== Configuração =====================
#define TAM       10000 //Tamanho menor do que o final para testar mais rapido
#define NUM_EXEC  2 //Mesma coisa do pq do tamanho


typedef struct {
    int chave;
    double valor;
} Registro; //Estrutura do que vai ser ordenado


static const unsigned int SEMENTES[20] = {
    12345, 54321, 111, 222, 333, 444, 555, 554, 777, 888,
    999, 10101, 20202, 30303, 40404, 50505, 50404, 70707, 80808, 90909
};//Sementes que vao ser usados para geração de vetores
//Mesma sementes sempre = Geração dos mesmos vetores semprem (Padronização)
//Poderia usar UMA semente se os 20 vetores fossem gerados de uma so vez
//Como ele gera 20x, e nao de uma vez, sao 20 sementes

// ===================== Geração dos vetores e numeros aleatorios =====================
int aleatorio_inteiro(int min, int max) {
    return min + (rand() % (max - min + 1));//Gera o valor da chave
}

double aleatorio_double(double min, double max) {
    return min + ((double)rand() / (double)RAND_MAX) * (max - min); // Gera o valor armazenado na estrutura
}
//OBS: A ordenação é feita pela chave.

void gerar_vetor_aleatorio(Registro *v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        v[i].chave = aleatorio_inteiro(100000, 1000000);
        v[i].valor = aleatorio_double(100000.0, 1000000.0);
    }
}//Gera o vetor aleatorio da Parte 1

void gerar_vetor_crescente(Registro *v, int n) {
    int i;
    int inicio = aleatorio_inteiro(100000, 300000);
    int x = inicio;

    for (i = 0; i < n; i++) {
        v[i].chave = x;
        v[i].valor = aleatorio_double(100000.0, 1000000.0);
        x += 100;
    }
}//Gera os vetores em ordem crescente da Parte 2

int main() {
    int r;

    Registro *base = (Registro*) malloc(sizeof(Registro) * TAM);
    if (base == NULL) {
        printf("Erro de alocacao de memoria.\n");
        return 1;
    }

    printf("TRABALHO – Preparacao\n");
    printf("N=%d | execucoes=%d\n\n", TAM, NUM_EXEC);

    printf("CENARIO 1: ALEATORIO\n");
    for (r = 0; r < NUM_EXEC; r++) {
        srand(SEMENTES[r]);
        gerar_vetor_aleatorio(base, TAM);
        printf("  exec %d seed %u: vetor gerado\n", r + 1, SEMENTES[r]);
    }//Imprime para ver se esta funcionando a geração dos vetores da P1

    printf("\nCENARIO 2: CRESCENTE\n");
    for (r = 0; r < NUM_EXEC; r++) {
        srand(SEMENTES[r]);
        gerar_vetor_crescente(base, TAM);
        printf("  exec %d seed %u: vetor gerado\n", r + 1, SEMENTES[r]);
    }//Imprime para ver se esta funcionando a geração dos vetores da P2 (Em ordem crescente)

    free(base);
    return 0;
}
