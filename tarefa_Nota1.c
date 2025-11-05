/*
  TAREFA NOTA-1 – InsertionSort x QuickSort (ordem decrescente)
  Autor: Nicolas Laredo Alves de Araujo – RA 24001613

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
#define TAM       10000
#define NUM_EXEC  2

// ===================== Tipos =====================
typedef struct {
    int chave;
    double valor;
} Registro;

// ===================== Sementes =====================
static const unsigned int SEMENTES[20] = {
    12345, 54321, 111, 222, 333, 444, 555, 666, 777, 888,
    999, 10101, 20202, 30303, 40404, 50505, 60606, 70707, 80808, 90909
};

// ===================== Geração e utilidades =====================
int aleatorio_inteiro(int min, int max) {
    return min + (rand() % (max - min + 1));
}

double aleatorio_double(double min, double max) {
    return min + ((double)rand() / (double)RAND_MAX) * (max - min);
}

void gerar_vetor_aleatorio(Registro *v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        v[i].chave = aleatorio_inteiro(100000, 1000000);
        v[i].valor = aleatorio_double(100000.0, 1000000.0);
    }
}

void gerar_vetor_crescente(Registro *v, int n) {
    int i;
    int inicio = aleatorio_inteiro(100000, 300000);
    int x = inicio;

    for (i = 0; i < n; i++) {
        v[i].chave = x;
        v[i].valor = aleatorio_double(100000.0, 1000000.0);
        x += 100;
    }
}

void copiar_vetor(Registro *dst, const Registro *src, int n) {
    int i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

void troca(Registro *a, Registro *b) {
    Registro t = *a;
    *a = *b;
    *b = t;
}

// ===================== InsertionSort (decrescente) =====================
double insercao(Registro *v, int n) {
    clock_t ini = clock();

    int i, j;
    for (i = 1; i < n; i++) {
        for (j = i; j > 0; j--) {
            if (v[j - 1].chave < v[j].chave) {
                troca(&v[j - 1], &v[j]);
            } else {
                break;
            }
        }
    }

    return (double)(clock() - ini) / (double)CLOCKS_PER_SEC;
}

// ===================== QuickSort (pivô LI) =====================
// Partição no formato do slide (pivô em LI).
int particao(Registro *v, int LI, int LS) {
    int e = LI;
    int d = LS;
    int pivo = v[e].chave;

    while (e < d) {
        while ((v[e].chave >= pivo) && (e < LS)) e++;
        while ((v[d].chave  < pivo) && (d > LI)) d--;
        if (e < d) {
            Registro aux = v[e];
            v[e] = v[d];
            v[d] = aux;
        }
    }

    {
        Registro aux = v[LI];
        v[LI] = v[d];
        v[d] = aux;
    }

    return d;
}

/* Recursiona no lado menor e itera no lado maior (evita pilha profunda). */
static void qs_li(Registro *v, int LI, int LS) {
    while (LI < LS) {
        int p = particao(v, LI, LS);

        if (p - LI < LS - p) {
            qs_li(v, LI, p - 1);
            LI = p + 1;
        } else {
            qs_li(v, p + 1, LS);
            LS = p - 1;
        }
    }
}

double quicksort_li(Registro *v, int n) {
    clock_t t = clock();
    qs_li(v, 0, n - 1);
    return (double)(clock() - t) / (double)CLOCKS_PER_SEC;
}

// ===================== Principal =====================
int main(void) {
    int r;

    Registro base = (Registro) malloc(sizeof(Registro) * TAM);
    Registro work = (Registro) malloc(sizeof(Registro) * TAM);
    if (base == NULL || work == NULL) {
        printf("Erro de alocacao de memoria.\n");
        free(base);
        free(work);
        return 1;
    }

    printf("TRABALHO – INS x QS (LI)\n");
    printf("N=%d | execucoes=%d\n\n", TAM, NUM_EXEC);

    printf("CENARIO 1: ALEATORIO\n");
    printf("exec seed    INS(s)     QS_LI(s)\n");

    for (r = 0; r < NUM_EXEC; r++) {
        double tins;
        double tli;

        srand(SEMENTES[r]);
        gerar_vetor_aleatorio(base, TAM);

        copiar_vetor(work, base, TAM);
        tins = insercao(work, TAM);

        copiar_vetor(work, base, TAM);
        tli = quicksort_li(work, TAM);

        printf("%3d  %6u  %8.3f   %9.6f\n",
               r + 1, SEMENTES[r], tins, tli);
    }

    printf("\nCENARIO 2: CRESCENTE\n");
    printf("exec seed    INS(s)     QS_LI(s)\n");

    for (r = 0; r < NUM_EXEC; r++) {
        double tins;
        double tli;

        srand(SEMENTES[r]);
        gerar_vetor_crescente(base, TAM);

        copiar_vetor(work, base, TAM);
        tins = insercao(work, TAM);

        copiar_vetor(work, base, TAM);
        tli = quicksort_li(work, TAM);

        printf("%3d  %6u  %8.3f   %9.6f\n",
               r + 1, SEMENTES[r], tins, tli);
    }

    free(base);
    free(work);
    return 0;
}