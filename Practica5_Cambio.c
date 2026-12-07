#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>

#define INF (INT_MAX - 1)

static int min_int(int a, int b) {
    return (a < b) ? a : b;
}

/* =========================================================
 * 1. RECURSIVIDAD INGENUA
 * Complejidad temporal: O(m^V) en el peor caso
 * Complejidad espacial: O(V) por la pila de llamadas
 * ========================================================= */
int cambio_recursivo(int monto, const int *monedas, int m) {
    if (monto == 0) {
        return 0;
    }
    if (monto < 0) {
        return INF;
    }

    int mejor = INF;
    for (int j = 0; j < m; j++) {
        if (monedas[j] <= monto) {
            int sub = cambio_recursivo(monto - monedas[j], monedas, m);
            if (sub != INF) {
                mejor = min_int(mejor, 1 + sub);
            }
        }
    }
    return mejor;
}

/* =========================================================
 * 2. MEMOIZACIÓN (Top-Down)
 * Complejidad temporal: O(V * m)
 * Complejidad espacial: O(V) tabla + O(V) pila
 * ========================================================= */
static int memo_aux(int monto, const int *monedas, int m, int *memo) {
    if (monto == 0) {
        return 0;
    }
    if (monto < 0) {
        return INF;
    }
    if (memo[monto] != -1) {
        return memo[monto];
    }

    int mejor = INF;
    for (int j = 0; j < m; j++) {
        if (monedas[j] <= monto) {
            int sub = memo_aux(monto - monedas[j], monedas, m, memo);
            if (sub != INF) {
                mejor = min_int(mejor, 1 + sub);
            }
        }
    }

    memo[monto] = mejor;
    return mejor;
}

int cambio_memoizacion(int monto, const int *monedas, int m) {
    int *memo = (int *)malloc((size_t)(monto + 1) * sizeof(int));
    if (!memo) {
        perror("Error al asignar memoria para memoizacion");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i <= monto; i++) {
        memo[i] = -1;
    }

    int resultado = memo_aux(monto, monedas, m, memo);
    free(memo);
    return resultado;
}

/* =========================================================
 * 3. TABULACIÓN (Bottom-Up)
 * Complejidad temporal: O(V * m)
 * Complejidad espacial: O(V)
 * ========================================================= */
int cambio_tabulacion(int monto, const int *monedas, int m) {
    int *dp = (int *)malloc((size_t)(monto + 1) * sizeof(int));
    if (!dp) {
        perror("Error al asignar memoria para tabulacion");
        exit(EXIT_FAILURE);
    }

    dp[0] = 0;
    for (int i = 1; i <= monto; i++) {
        dp[i] = INF;
    }

    for (int i = 1; i <= monto; i++) {
        for (int j = 0; j < m; j++) {
            if (monedas[j] <= i && dp[i - monedas[j]] != INF) {
                dp[i] = min_int(dp[i], 1 + dp[i - monedas[j]]);
            }
        }
    }

    int resultado = dp[monto];
    free(dp);
    return resultado;
}

static void imprimir_resultado(const char *etiqueta, int monedas_req, double tiempo_ms) {
    if (monedas_req == INF) {
        printf("[%s] Sin solucion posible | Tiempo: %.4f ms\n", etiqueta, tiempo_ms);
    } else {
        printf("[%s] Minimo de monedas: %d | Tiempo: %.4f ms\n", etiqueta, monedas_req, tiempo_ms);
    }
}

int main(void) {
    /* Denominaciones elegidas para que el enfoque voraz no siempre sea óptimo */
    int monedas[] = {1, 4, 6};
    int m = (int)(sizeof(monedas) / sizeof(monedas[0]));
    int monto = 18; /* Óptimo: 6 + 6 + 6 = 3 monedas (voraz daría 6+6+4+1+1 = 5) */

    clock_t inicio, fin;
    double tiempo_ms;

    printf("=== PROBLEMA DEL CAMBIO (MINIMO DE MONEDAS) ===\n");
    printf("Monto objetivo: %d | Denominaciones: %d\n\n", monto, m);

    inicio = clock();
    int res_rec = cambio_recursivo(monto, monedas, m);
    fin = clock();
    tiempo_ms = ((double)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0;
    imprimir_resultado("Recursividad ingenua", res_rec, tiempo_ms);

    inicio = clock();
    int res_memo = cambio_memoizacion(monto, monedas, m);
    fin = clock();
    tiempo_ms = ((double)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0;
    imprimir_resultado("Memoizacion", res_memo, tiempo_ms);

    inicio = clock();
    int res_tab = cambio_tabulacion(monto, monedas, m);
    fin = clock();
    tiempo_ms = ((double)(fin - inicio) / CLOCKS_PER_SEC) * 1000.0;
    imprimir_resultado("Tabulacion", res_tab, tiempo_ms);

    return 0;
}