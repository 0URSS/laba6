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

/* списки смежности по матрице */
void matrix_to_lists(int n, int m[MAXV][MAXV],
    int adj[MAXV][MAXV], int deg[MAXV]) {
    for (int i = 0; i < n; i++) {
        deg[i] = 0;
        for (int j = 0; j < n; j++)
            if (m[i][j])
                adj[i][deg[i]++] = j;
    }
}

/* печатает списки смежности */
void print_lists(int n, int adj[MAXV][MAXV], int deg[MAXV]) {
    for (int i = 0; i < n; i++) {
        printf("%2d:", i + 1);
        for (int j = 0; j < deg[i]; j++)
            printf(" %d", adj[i][j] + 1);
        printf("\n");
    }
}

/* сортирует списки по возрастанию */
void sort_lists(int n, int adj[MAXV][MAXV], int deg[MAXV]) {
    for (int i = 0; i < n; i++)
        for (int a = 1; a < deg[i]; a++) {
            int x = adj[i][a], b = a - 1;
            while (b >= 0 && adj[i][b] > x) {
                adj[i][b + 1] = adj[i][b];
                b--;
            }
            adj[i][b + 1] = x;
        }
}

/* отождествляет u и v, петля только при make_loop */
void merge_matrix(int n, int m[MAXV][MAXV], int u, int v, int make_loop,
    int r[MAXV][MAXV], int* rn) {
    int map[MAXV], k = 0, z = n - 2;
    for (int i = 0; i < n; i++)
        map[i] = (i == u || i == v) ? z : k++;

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1; j++)
            r[i][j] = 0;

    for (int i = 0; i < n; i++) {
        if (i == u || i == v) continue;
        for (int j = 0; j < n; j++) {
            if (j == u || j == v) continue;
            if (m[i][j]) r[map[i]][map[j]] = 1;
        }
    }

    for (int w = 0; w < n; w++) {
        if (w == u || w == v) continue;
        if (m[w][u] || m[w][v]) {
            r[map[w]][z] = 1;
            r[z][map[w]] = 1;
        }
    }

    if (make_loop && m[u][v])
        r[z][z] = 1;

    *rn = n - 1;
}

/* то же по спискам смежности */
void merge_lists(int n, int adj[MAXV][MAXV], int deg[MAXV], int u, int v,
    int has_edge, int make_loop,
    int r[MAXV][MAXV], int rdeg[MAXV], int* rn) {
    int map[MAXV], k = 0, z = n - 2, used[MAXV];

    for (int i = 0; i < n; i++)
        map[i] = (i == u || i == v) ? z : k++;

    for (int i = 0; i < n - 1; i++)
        rdeg[i] = 0;

    for (int i = 0; i < n; i++) {
        if (i == u || i == v) continue;
        int ni = map[i];
        for (int j = 0; j < MAXV; j++) used[j] = 0;
        for (int t = 0; t < deg[i]; t++) {
            int j = adj[i][t];
            int w = (j == u || j == v) ? z : map[j];
            if (!used[w]) {
                used[w] = 1;
                r[ni][rdeg[ni]++] = w;
            }
        }
    }

    for (int j = 0; j < MAXV; j++) used[j] = 0;
    for (int t = 0; t < deg[u]; t++) {
        int j = adj[u][t];
        if (j == u || j == v) continue;
        int w = map[j];
        if (!used[w]) {
            used[w] = 1;
            r[z][rdeg[z]++] = w;
        }
    }
    for (int t = 0; t < deg[v]; t++) {
        int j = adj[v][t];
        if (j == u || j == v) continue;
        int w = map[j];
        if (!used[w]) {
            used[w] = 1;
            r[z][rdeg[z]++] = w;
        }
    }

    if (make_loop && has_edge)
        r[z][rdeg[z]++] = z;

    *rn = n - 1;
}

/* все связи v копируются в обе новые вершины */
void split_matrix(int n, int m[MAXV][MAXV], int v,
    int r[MAXV][MAXV], int* rn) {
    int map[MAXV], nn = n + 1, v1 = n - 1, v2 = n;

    for (int i = 0; i < n; i++)
        if (i != v) map[i] = (i < v) ? i : i - 1;

    for (int i = 0; i < nn; i++)
        for (int j = 0; j < nn; j++)
            r[i][j] = 0;

    for (int i = 0; i < n; i++) {
        if (i == v) continue;
        for (int j = 0; j < n; j++) {
            if (j == v) continue;
            if (m[i][j]) r[map[i]][map[j]] = 1;
        }
    }

    for (int w = 0; w < n; w++) {
        if (w == v || m[v][w] == 0) continue;
        int nw = map[w];
        r[v1][nw] = 1;
        r[nw][v1] = 1;
        r[v2][nw] = 1;
        r[nw][v2] = 1;
    }

    r[v1][v2] = 1;
    r[v2][v1] = 1;

    *rn = nn;
}

/* то же по спискам смежности */
void split_lists(int n, int adj[MAXV][MAXV], int deg[MAXV], int v,
    int r[MAXV][MAXV], int rdeg[MAXV], int* rn) {
    int map[MAXV], nn = n + 1, v1 = n - 1, v2 = n;

    for (int i = 0; i < n; i++)
        if (i != v) map[i] = (i < v) ? i : i - 1;

    for (int i = 0; i < nn; i++)
        rdeg[i] = 0;

    for (int i = 0; i < n; i++) {
        if (i == v) continue;
        int ni = map[i];
        for (int t = 0; t < deg[i]; t++) {
            int j = adj[i][t];
            if (j == v) continue;
            r[ni][rdeg[ni]++] = map[j];
        }
    }

    for (int t = 0; t < deg[v]; t++) {
        int j = adj[v][t];
        if (j == v) continue;
        int w = map[j];
        r[v1][rdeg[v1]++] = w;
        r[w][rdeg[w]++] = v1;
        r[v2][rdeg[v2]++] = w;
        r[w][rdeg[w]++] = v2;
    }

    r[v1][rdeg[v1]++] = v2;
    r[v2][rdeg[v2]++] = v1;

    *rn = nn;
}

/* два графа разного размера, выбор графа, три операции */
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

    int g;
    printf("\nВыберите граф (1 - G1, 2 - G2): ");
    if (scanf("%d", &g) != 1 || (g != 1 && g != 2)) {
        printf("Ошибка: граф должен быть 1 или 2\n");
        return 1;
    }

    int n = (g == 1) ? n1 : n2;

    int base[MAXV][MAXV];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            base[i][j] = (g == 1) ? G1[i][j] : G2[i][j];

    int adj[MAXV][MAXV], deg[MAXV];
    matrix_to_lists(n, base, adj, deg);

    int rmat[MAXV][MAXV], adjr[MAXV][MAXV], degr[MAXV], rn;
    int u, v;

    printf("Отождествление вершин. Введите u и v: ");
    if (scanf("%d %d", &u, &v) != 2 ||
        u < 1 || u > n || v < 1 || v > n || u == v) {
        printf("Ошибка: нужны две различные вершины от 1 до %d\n", n);
        return 1;
    }
    u--; v--;

    int has_edge = base[u][v];

    merge_matrix(n, base, u, v, 1, rmat, &rn);
    printf("Отождествление вершин %d и %d\n", u + 1, v + 1);
    printf("Матрица результата:\n");
    print_matrix(rn, rmat);

    merge_lists(n, adj, deg, u, v, has_edge, 1, adjr, degr, &rn);
    sort_lists(rn, adjr, degr);
    printf("\nСписки смежности результата:\n");
    print_lists(rn, adjr, degr);

    printf("\nСтягивание ребра. Введите u и v: ");
    if (scanf("%d %d", &u, &v) != 2 ||
        u < 1 || u > n || v < 1 || v > n || u == v) {
        printf("Ошибка: нужны две различные вершины от 1 до %d\n", n);
        return 1;
    }
    u--; v--;

    if (base[u][v] == 0) {
        printf("Ошибка: ребра (%d, %d) нет\n", u + 1, v + 1);
        return 1;
    }

    merge_matrix(n, base, u, v, 0, rmat, &rn);
    printf("Стягивание ребра (%d, %d)\n", u + 1, v + 1);
    printf("Матрица результата:\n");
    print_matrix(rn, rmat);

    merge_lists(n, adj, deg, u, v, 1, 0, adjr, degr, &rn);
    sort_lists(rn, adjr, degr);
    printf("\nСписки смежности результата:\n");
    print_lists(rn, adjr, degr);

    printf("\nРасщепление вершины. Введите v: ");
    if (scanf("%d", &v) != 1 || v < 1 || v > n) {
        printf("Ошибка: вершина должна быть от 1 до %d\n", n);
        return 1;
    }
    v--;

    split_matrix(n, base, v, rmat, &rn);
    printf("Расщепление вершины %d; v1 = %d, v2 = %d\n", v + 1, n, n + 1);
    printf("Матрица результата:\n");
    print_matrix(rn, rmat);

    split_lists(n, adj, deg, v, adjr, degr, &rn);
    sort_lists(rn, adjr, degr);
    printf("\nСписки смежности результата:\n");
    print_lists(rn, adjr, degr);

    return 0;
}
