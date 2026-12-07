#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

/* =========================================================
 * 1. RECURSIVIDAD INGENUA (LCSq)
 * Complejidad temporal: O(2^(n + m)) en el peor caso
 * Complejidad espacial: O(n + m) por la pila de llamadas
 * ========================================================= */
int lcsq_recursivo(const char *a, const char *b, int i, int j) {
    if (i == 0 || j == 0) {
        return 0;
    }

    if (a[i - 1] == b[j - 1]) {
        return 1 + lcsq_recursivo(a, b, i - 1, j - 1);
    }

    return max_int(
        lcsq_recursivo(a, b, i - 1, j),
        lcsq_recursivo(a, b, i, j - 1)
    );
}

/* =========================================================
 * 2. MEMOIZACIÓN (Top-Down) (LCSq)
 * Complejidad temporal: O(n * m)
 * Complejidad espacial: O(n * m) tabla + O(n + m) pila
 * ========================================================= */
static int memo_aux(const char *a, const char *b, int i, int j, int *memo, int cols) {
    if (i == 0 || j == 0) {
        return 0;
    }

    int idx = i * cols + j;
    if (memo[idx] != -1) {
        return memo[idx];
    }

    int res;
    if (a[i - 1] == b[j - 1]) {
        res = 1 + memo_aux(a, b, i - 1, j - 1, memo, cols);
    } else {
        res = max_int(
            memo_aux(a, b, i - 1, j, memo, cols),
            memo_aux(a, b, i, j - 1, memo, cols)
        );
    }

    memo[idx] = res;
    return res;
}

int lcsq_memoizacion(const char *a, const char *b, int n, int m) {
    int cols = m + 1;
    int total = (n + 1) * cols;
    int *memo = (int *)malloc((size_t)total * sizeof(int));
    if (!memo) {
        perror("Error al asignar memoria para memoizacion");
        exit(EXIT_FAILURE);
    }

    for (int k = 0; k < total; k++) {
        memo[k] = -1;
    }

    int resultado = memo_aux(a, b, n, m, memo, cols);
    free(memo);
    return resultado;
}

/* =========================================================
 * 3. TABULACIÓN (Bottom-Up) (LCSq)
 * Complejidad temporal: O(n * m)
 * Complejidad espacial: O(n * m)
 * ========================================================= */
int lcsq_tabulacion(const char *a, const char *b, int n, int m) {
    int cols = m + 1;
    int total = (n + 1) * cols;
    int *dp = (int *)calloc((size_t)total, sizeof(int));
    if (!dp) {
        perror("Error al asignar memoria para tabulacion");
        exit(EXIT_FAILURE);
    }

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) {
                dp[i * cols + j] = 1 + dp[(i - 1) * cols + (j - 1)];
            } else {
                dp[i * cols + j] = max_int(
                    dp[(i - 1) * cols + j],
                    dp[i * cols + (j - 1)]
                );
            }
        }
    }

    int resultado = dp[n * cols + m];
    free(dp);
    return resultado;
}

int main(void) {
    const char *a = "AGGTAB";
    const char *b = "GXTXAYB";
    int n = (int)strlen(a);
    int m = (int)strlen(b);

    clock_t inicio, fin;
    double tiempo_ms;

    printf("=== SUBSECUENCIA COMUN MAS LARGA (LCSq) ===\n");
    printf("Cadena A: \"%s\" (%d) | Cadena B: \"%s\" (%d)\n\n", a, n, b, m);

    inicio = clock();
    int res_rec = lcsq_recursivo(a, b, n, m);
    fin = clock();
    tiempo_ms = ((double)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0;
    printf("[Recursividad ingenua] Longitud LCSq: %d | Tiempo: %.4f ms\n", res_rec, tiempo_ms);

    inicio = clock();
    int res_memo = lcsq_memoizacion(a, b, n, m);
    fin = clock();
    tiempo_ms = ((double)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0;
    printf("[Memoizacion]          Longitud LCSq: %d | Tiempo: %.4f ms\n", res_memo, tiempo_ms);

    inicio = clock();
    int res_tab = lcsq_tabulacion(a, b, n, m);
    fin = clock();
    tiempo_ms = ((double)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0;
    printf("[Tabulacion]           Longitud LCSq: %d | Tiempo: %.4f ms\n", res_tab, tiempo_ms);

    return 0;
}