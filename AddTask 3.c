#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <windows.h>

#define MAXV 101

/* случайный граф, ребро с вероятностью 1/2 */
void generate(int n, int m[MAXV][MAXV]) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            m[i][j] = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (rand() % 2)
                m[i][j] = m[j][i] = 1;
}

/* печатает матрицу с подписями */
void print_matrix(int n, int m[MAXV][MAXV]) {
    printf("    ");
    for (int j = 0; j < n; j++)
        printf("%3d", j + 1);
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("%3d ", i + 1);
        for (int j = 0; j < n; j++)
            printf("%3d", m[i][j]);
        printf("\n");
    }
}

/* дополняет матрицу нулями до порядка N */
void make_order(int n, int N, int src[MAXV][MAXV], int dst[MAXV][MAXV]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            dst[i][j] = (i < n && j < n) ? src[i][j] : 0;
}

/* объединение, OR на N вершинах */
void union_matrix(int N, int a[MAXV][MAXV], int b[MAXV][MAXV], int r[MAXV][MAXV]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            r[i][j] = a[i][j] | b[i][j];
}

/* пересечение, AND на M вершинах */
void inter_matrix(int M, int a[MAXV][MAXV], int b[MAXV][MAXV], int r[MAXV][MAXV]) {
    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++)
            r[i][j] = a[i][j] & b[i][j];
}

/* кольцевая сумма, XOR на N вершинах */
void ring_matrix(int N, int a[MAXV][MAXV], int b[MAXV][MAXV], int r[MAXV][MAXV]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            r[i][j] = a[i][j] ^ b[i][j];
}

/* убирает изолированные вершины и нумерует заново */
void drop_isolated(int N, int m[MAXV][MAXV], int r[MAXV][MAXV],
    int* rn, int removed[MAXV], int* rk) {
    int keep[MAXV], k = 0;
    *rk = 0;

    for (int i = 0; i < N; i++) {
        int deg = 0;
        for (int j = 0; j < N; j++)
            deg += m[i][j];
        if (deg > 0) {
            keep[i] = k++;
        }
        else {
            keep[i] = -1;
            removed[(*rk)++] = i;
        }
    }

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            r[i][j] = 0;

    for (int i = 0; i < N; i++) {
        if (keep[i] < 0) continue;
        for (int j = 0; j < N; j++) {
            if (keep[j] < 0) continue;
            r[keep[i]][keep[j]] = m[i][j];
        }
    }

    *rn = k;
}

/* два графа разного размера, пересечение и кольцевая сумма без изолированных вершин */
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    int n1, n2;
    printf("Введите число вершин для G1: ");
    if (scanf("%d", &n1) != 1 || n1 < 2 || n1 > 100) {
        printf("Ошибка: число вершин должно быть от 2 до 100\n");
        return 1;
    }
    printf("Введите число вершин для G2: ");
    if (scanf("%d", &n2) != 1 || n2 < 2 || n2 > 100) {
        printf("Ошибка: число вершин должно быть от 2 до 100\n");
        return 1;
    }

    int G1[MAXV][MAXV], G2[MAXV][MAXV];
    generate(n1, G1);
    generate(n2, G2);

    printf("G1, матрица смежности:\n");
    print_matrix(n1, G1);
    printf("\nG2, матрица смежности:\n");
    print_matrix(n2, G2);

    int N = (n1 > n2) ? n1 : n2;
    int M = (n1 < n2) ? n1 : n2;
    int A1[MAXV][MAXV], A2[MAXV][MAXV];
    make_order(n1, N, G1, A1);
    make_order(n2, N, G2, A2);

    int rmat[MAXV][MAXV], rres[MAXV][MAXV], removed[MAXV], rn, rk;

    union_matrix(N, A1, A2, rmat);
    printf("\nОбъединение (n = %d):\n", N);
    print_matrix(N, rmat);

    inter_matrix(M, A1, A2, rmat);
    drop_isolated(M, rmat, rres, &rn, removed, &rk);

    if (rk > 0) {
        printf("\nУдалены изолированные вершины:");
        for (int i = 0; i < rk; i++)
            printf(" %d", removed[i] + 1);
        printf("\n");
    }
    else {
        printf("\nИзолированных вершин нет\n");
    }

    printf("Пересечение (n = %d):\n", rn);
    if (rn > 0)
        print_matrix(rn, rres);
    else
        printf("    (пустой граф)\n");

    ring_matrix(N, A1, A2, rmat);
    drop_isolated(N, rmat, rres, &rn, removed, &rk);

    if (rk > 0) {
        printf("\nУдалены изолированные вершины:");
        for (int i = 0; i < rk; i++)
            printf(" %d", removed[i] + 1);
        printf("\n");
    }
    else {
        printf("\nИзолированных вершин нет\n");
    }

    printf("Кольцевая сумма (n = %d):\n", rn);
    if (rn > 0)
        print_matrix(rn, rres);
    else
        printf("    (пустой граф)\n");

    return 0;
}
