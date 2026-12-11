#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <windows.h>

#define MAXV 100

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

/* печатает списки смежности */
void print_lists(int n, int m[MAXV][MAXV]) {
    for (int i = 0; i < n; i++) {
        printf("%2d:", i + 1);
        for (int j = 0; j < n; j++)
            if (m[i][j])
                printf(" %d", j + 1);
        printf("\n");
    }
}

/* ввод двух графов одного размера, вывод матриц и списков */
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));

    int n;
    printf("Введите число вершин: ");
    if (scanf("%d", &n) != 1 || n < 2 || n > MAXV) {
        printf("Ошибка: число вершин должно быть от 2 до %d\n", MAXV);
        return 1;
    }

    int M1[MAXV][MAXV], M2[MAXV][MAXV];
    generate(n, M1);
    generate(n, M2);

    printf("\nG1, матрица смежности:\n");
    print_matrix(n, M1);
    printf("\nG1, списки смежности:\n");
    print_lists(n, M1);

    printf("\nG2, матрица смежности:\n");
    print_matrix(n, M2);
    printf("\nG2, списки смежности:\n");
    print_lists(n, M2);

    return 0;
}
