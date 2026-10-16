#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h> // Necessário para a função sqrt() do desvio padrão.
#include <stdbool.h>
 
#define REPETICOES     10
#define NUM_ALGORITMOS 2
#define NUM_CENARIOS   2
 
long long contador_trocas = 0;
 
typedef void (*FuncOrdenacao)(int[], int);
 
// ---------------------------------------------------------------
// Funções auxiliares
// ---------------------------------------------------------------
 
// Toda troca de elementos passa por aqui, então o contador vale para qualquer algoritmo.
void troca(int *A, int *B) {
    int tmp = *A;
    *A = *B;
    *B = tmp;
    contador_trocas++;
}
 
int* copiar_vetor(int *origem, int tamanho) {
    int *copia = (int*)malloc(tamanho * sizeof(int));
    if (copia == NULL) {
        printf("Erro de alocacao de memoria!\n");
        exit(1);
    }
    memcpy(copia, origem, tamanho * sizeof(int));
    return copia;
}
 
bool esta_ordenado(int v[], int n) {
    for (int i = 0; i < n - 1; i++)
        if (v[i] > v[i + 1]) return false;
    return true;
}
 
// ---------------------------------------------------------------
// Bubble sort
// ---------------------------------------------------------------
 
void bubble_sort(int X[], int N) {
    bool TROCA = true;
 
    while (TROCA) {
        TROCA = false;
        for (int i = 0; i < N - 1; i++) {
            if (X[i] > X[i + 1]) {
                troca(&X[i], &X[i + 1]);
                TROCA = true;
            }
        }
    }
}
 
// ---------------------------------------------------------------
// Quick sort
// ---------------------------------------------------------------
 
int particiona(int *V, int inicio, int final) {
    int esq = inicio;
    int dir = final;
    int pivo = V[inicio];
 
    while (esq < dir) {
        while (esq <= final && V[esq] <= pivo)
            esq++;
 
        while (dir >= 0 && V[dir] > pivo)
            dir--;
 
        if (esq < dir)
            troca(&V[esq], &V[dir]);      // troca contada
    }
 
    // Coloca o pivô na posição final (equivale a V[inicio] = V[dir]; V[dir] = pivo;)
    if (inicio != dir)
        troca(&V[inicio], &V[dir]);       // troca contada
 
    return dir;
}
 
// Recursão só na MENOR partição; a maior é tratada pelo laço (sem nova chamada).
// Assim a profundidade da pilha fica em no máximo ~log2(n), mesmo no pior caso
// (vetor inversamente ordenado), evitando estouro de pilha. O resultado e a
// contagem de trocas são exatamente os mesmos do Quick Sort recursivo normal.
void quick_sort_rec(int *V, int inicio, int final) {
    while (inicio < final) {
        int pos = particiona(V, inicio, final);
 
        if (pos - inicio < final - pos) {
            quick_sort_rec(V, inicio, pos - 1);   // esquerda é menor: recursão nela
            inicio = pos + 1;                     // continua no laço com a direita
        } else {
            quick_sort_rec(V, pos + 1, final);    // direita é menor: recursão nela
            final = pos - 1;                      // continua no laço com a esquerda
        }
    }
}
 
// Adaptador para ter a mesma assinatura do bubble_sort: (vetor, tamanho)
void quick_sort(int X[], int N) {
    quick_sort_rec(X, 0, N - 1);
}
 
// ---------------------------------------------------------------
// Estatística
// ---------------------------------------------------------------
 
double calcular_media(double valores[], int n) {
    double soma = 0.0;
    for (int i = 0; i < n; i++) soma += valores[i];
    return soma / n;
}
 
// Desvio padrão amostral
double calcular_desvio_padrao(double valores[], int n, double media) {
    double soma_quadrados = 0.0;
    for (int i = 0; i < n; i++) {
        soma_quadrados += (valores[i] - media) * (valores[i] - media);
    }
    return sqrt(soma_quadrados / (n - 1));
}
 
// Formata número com vírgula decimal (o Excel em português abre o CSV direto, sem bagunçar)
void formatar(char *buf, size_t tam, double valor, int casas) {
    snprintf(buf, tam, "%.*f", casas, valor);
    for (char *p = buf; *p; p++)
        if (*p == '.') *p = ',';
}
 
// ---------------------------------------------------------------
// Geradores de cenários
// ---------------------------------------------------------------
 
void gerar_aleatorio(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = rand() % (n * 10);
}
 
void gerar_ordenado_inversamente(int arr[], int n) {
    for (int i = 0; i < n; i++) arr[i] = n - i;
}
 
// ---------------------------------------------------------------
// Experimento
// ---------------------------------------------------------------
 
typedef struct {
    const char   *nome;
    FuncOrdenacao func;
} Algoritmo;
 
const Algoritmo ALGORITMOS[NUM_ALGORITMOS] = {
    {"Bubble Sort", bubble_sort},
    {"Quick Sort",  quick_sort}
};
 
const char *CENARIOS[NUM_CENARIOS] = {"Aleatorio", "Inversamente ordenado"};
 
void rodar_experimento(FILE *arquivo, int tamanho) {
    printf("\nN = %d (%d repeticoes por cenario)\n", tamanho, REPETICOES);
 
    int *base = (int*)malloc(tamanho * sizeof(int));
    if (base == NULL) {
        printf("Erro de alocacao de memoria!\n");
        exit(1);
    }
 
    for (int c = 0; c < NUM_CENARIOS; c++) {
        double tempos[NUM_ALGORITMOS][REPETICOES];
        double trocas[NUM_ALGORITMOS][REPETICOES];
 
        for (int r = 0; r < REPETICOES; r++) {
            // Mesma entrada para os dois algoritmos => comparação justa
            if (c == 0) gerar_aleatorio(base, tamanho);
            else        gerar_ordenado_inversamente(base, tamanho);
 
            for (int a = 0; a < NUM_ALGORITMOS; a++) {
                int *copia = copiar_vetor(base, tamanho);
 
                contador_trocas = 0;
                clock_t inicio = clock();
                ALGORITMOS[a].func(copia, tamanho);
                clock_t fim = clock();
 
                if (!esta_ordenado(copia, tamanho)) {
                    printf("\nERRO: %s nao ordenou o vetor corretamente!\n", ALGORITMOS[a].nome);
                    exit(1);
                }
 
                tempos[a][r] = ((double)(fim - inicio)) / CLOCKS_PER_SEC * 1000.0;
                trocas[a][r] = (double)contador_trocas;
                free(copia);
            }
 
            printf("\r  [%s] repeticao %d/%d   ", CENARIOS[c], r + 1, REPETICOES);
            fflush(stdout);
        }
        printf("\r%60s\r", ""); // limpa a linha de progresso
 
        for (int a = 0; a < NUM_ALGORITMOS; a++) {
            double t_media = calcular_media(tempos[a], REPETICOES);
            double t_dp    = calcular_desvio_padrao(tempos[a], REPETICOES, t_media);
            double s_media = calcular_media(trocas[a], REPETICOES);
            double s_dp    = calcular_desvio_padrao(trocas[a], REPETICOES, s_media);
 
            char tm[32], td[32], sm[32], sd[32];
            formatar(tm, sizeof tm, t_media, 4);
            formatar(td, sizeof td, t_dp,    4);
            formatar(sm, sizeof sm, s_media, 2);
            formatar(sd, sizeof sd, s_dp,    2);
 
            // Linha do CSV: um valor por coluna, sem espaços extras
            fprintf(arquivo, "%s;%d;%s;%s;%s;%s;%s\n",
                    ALGORITMOS[a].nome, tamanho, CENARIOS[c], tm, td, sm, sd);
            fflush(arquivo); // grava no disco a cada linha, mesmo se interrompido
 
            // Linha da tabela no terminal (alinhada)
            printf("| %-11s | %6d | %-21s | %14s | %12s | %18s | %16s |\n",
                   ALGORITMOS[a].nome, tamanho, CENARIOS[c], tm, td, sm, sd);
        }
    }
 
    free(base);
}
 
void imprimir_cabecalho_tabela(void) {
    printf("+-------------+--------+-----------------------+----------------+--------------+--------------------+------------------+\n");
    printf("| %-11s | %-6s | %-21s | %14s | %12s | %18s | %16s |\n",
           "Algoritmo", "N", "Cenario", "Tempo medio ms", "Tempo DP ms", "Trocas media", "Trocas DP");
    printf("+-------------+--------+-----------------------+----------------+--------------+--------------------+------------------+\n");
}
 
int main() {
    srand(time(NULL));
 
    FILE *arquivo = fopen("resultados_estatisticos.csv", "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo CSV!\n");
        return 1;
    }
 
    // BOM UTF-8: faz o Excel reconhecer a codificação corretamente
    fputs("\xEF\xBB\xBF", arquivo);
 
    // Cabeçalho único, com colunas para o algoritmo e unidades
    fprintf(arquivo, "Algoritmo;N;Cenario;Tempo medio (ms);Tempo DP (ms);Trocas media;Trocas DP\n");
 
    int tamanhos[] = {1000, 10000, 100000};
    int qtd = sizeof(tamanhos) / sizeof(tamanhos[0]);
 
    for (int i = 0; i < qtd; i++) {
        if (i == 0) imprimir_cabecalho_tabela();
        rodar_experimento(arquivo, tamanhos[i]);
    }
    printf("+-------------+--------+-----------------------+----------------+--------------+--------------------+------------------+\n");
 
    fclose(arquivo);
    printf("\nExperimento concluido! Arquivo 'resultados_estatisticos.csv' gerado.\n");
    return 0;
}