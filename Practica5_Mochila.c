#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

/* =========================================================
 * 1. RECURSIVIDAD INGENUA
 * Complejidad temporal: O(2^n)
 * Complejidad espacial: O(n) por la pila de llamadas
 * ========================================================= */
int mochila_recursiva(int n, int cap, const int *pesos, const int *valores) {
    if (n == 0 || cap == 0) {
        return 0;
    }

    if (pesos[n - 1] > cap) {
        return mochila_recursiva(n - 1, cap, pesos, valores);
    }

    int sin_tomar = mochila_recursiva(n - 1, cap, pesos, valores);
    int tomando = valores[n - 1] + mochila_recursiva(n - 1, cap - pesos[n - 1], pesos, valores);

    return max_int(sin_tomar, tomando);
}

/* =========================================================
 * 2. MEMOIZACIÓN (Top-Down)
 * Complejidad temporal: O(n * cap)
 * Complejidad espacial: O(n * cap) tabla + O(n) pila
 * ========================================================= */
static int memo_aux(int n, int cap, const int *pesos, const int *valores, int *memo, int max_cap) {
    if (n == 0 || cap == 0) {
        return 0;
    }

    int idx = n * (max_cap + 1) + cap;
    if (memo[idx] != -1) {
        return memo[idx];
    }

    int res;
    if (pesos[n - 1] > cap) {
        res = memo_aux(n - 1, cap, pesos, valores, memo, max_cap);
    } else {
        int sin_tomar = memo_aux(n - 1, cap, pesos, valores, memo, max_cap);
        int tomando = valores[n - 1] + memo_aux(n - 1, cap - pesos[n - 1], pesos, valores, memo, max_cap);
        res = max_int(sin_tomar, tomando);
    }

    memo[idx] = res;
    return res;
}

int mochila_memoizacion(int n, int cap, const int *pesos, const int *valores) {
    int total_celdas = (n + 1) * (cap + 1);
    int *memo = (int *)malloc((size_t)total_celdas * sizeof(int));
    if (!memo) {
        perror("Error al asignar memoria para memoizacion");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < total_celdas; i++) {
        memo[i] = -1;
    }

    int resultado = memo_aux(n, cap, pesos, valores, memo, cap);
    free(memo);
    return resultado;
}

/* =========================================================
 * 3. TABULACIÓN (Bottom-Up)
 * Complejidad temporal: O(n * cap)
 * Complejidad espacial: O(n * cap)
 * ========================================================= */
int mochila_tabulacion(int n, int cap, const int *pesos, const int *valores) {
    int cols = cap + 1;
    int total_celdas = (n + 1) * cols;
    int *dp = (int *)calloc((size_t)total_celdas, sizeof(int));
    if (!dp) {
        perror("Error al asignar memoria para tabulacion");
        exit(EXIT_FAILURE);
    }

    for (int i = 1; i <= n; i++) {
        for (int w = 1; w <= cap; w++) {
            if (pesos[i - 1] > w) {
                dp[i * cols + w] = dp[(i - 1) * cols + w];
            } else {
                int sin_tomar = dp[(i - 1) * cols + w];
                int tomando = valores[i - 1] + dp[(i - 1) * cols + (w - pesos[i - 1])];
                dp[i * cols + w] = max_int(sin_tomar, tomando);
            }
        }
    }

    int resultado = dp[n * cols + cap];
    free(dp);
    return resultado;
}

int main(void) {
    /* Caso de prueba inicial */
    int pesos[]   = {2, 3, 4, 5, 1, 7, 6};
    int valores[] = {3, 4, 5, 8, 2, 10, 9};
    int n = (int)(sizeof(pesos) / sizeof(pesos[0]));
    int capacidad = 12;

    clock_t inicio, fin;
    double tiempo_ms;

    printf("=== PROBLEMA DE LA MOCHILA (0/1) ===\n");
    printf("Objetos: %d | Capacidad maxima: %d\n\n", n, capacidad);

    inicio = clock();
    int res_rec = mochila_recursiva(n, capacidad, pesos, valores);
    fin = clock();
    tiempo_ms = ((double)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0;
    printf("[Recursividad ingenua] Valor maximo: %d | Tiempo: %.4f ms\n", res_rec, tiempo_ms);

    inicio = clock();
    int res_memo = mochila_memoizacion(n, capacidad, pesos, valores);
    fin = clock();
    tiempo_ms = ((double)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0;
    printf("[Memoizacion]          Valor maximo: %d | Tiempo: %.4f ms\n", res_memo, tiempo_ms);

    inicio = clock();
    int res_tab = mochila_tabulacion(n, capacidad, pesos, valores);
    fin = clock();
    tiempo_ms = ((double)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0;
    printf("[Tabulacion]           Valor maximo: %d | Tiempo: %.4f ms\n", res_tab, tiempo_ms);

    return 0;
}