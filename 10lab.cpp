#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <time.h>
#include <queue>
#include <climits>

using namespace std;

void BFS(int** G, int* vis, int numG, int cur) {
    queue <int> q;
    vis[cur] = 1;
    q.push(cur);
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        printf("%3d", v);
        for (int i = 0; i < numG; i++) {
            if (vis[i] == 0 && G[v][i] > 0) {  // Изменено с == 1 на > 0
                q.push(i);
                vis[i] = 1;
            }
        }
    }
}

void BFSD(int** G, int* dist, int numG, int cur) {
    queue <int> q;
    int v;
    for (int i = 0; i < numG; i++) {
        dist[i] = -1;
    }
    dist[cur] = 0;
    q.push(cur);
    while (!q.empty()) {
        v = q.front();
        q.pop();
        for (int i = 0; i < numG; i++) {
            if (G[v][i] > 0 && dist[i] == -1) {  // Изменено с == 1 на > 0
                q.push(i);
                dist[i] = dist[v] + 1;
            }
        }
    }
    printf("Расстояние от %d вершины до:\n", cur);
    for (int i = 0; i < numG; i++) {
        printf("%d: %d\n", i, dist[i]);
    }
}

void BFSD_matrix(int** G, int** GD, int numG) {
    // Инициализация матрицы расстояний
    for (int i = 0; i < numG; i++) {
        for (int j = 0; j < numG; j++) {
            if (i == j) {
                GD[i][j] = 0;
            }
            else if (G[i][j] > 0) {
                GD[i][j] = G[i][j];
            }
            else {
                GD[i][j] = INT_MAX;
            }
        }
    }

    // Алгоритм Флойда-Уоршелла для всех кратчайших путей
    for (int k = 0; k < numG; k++) {
        for (int i = 0; i < numG; i++) {
            for (int j = 0; j < numG; j++) {
                if (GD[i][k] < INT_MAX && GD[k][j] < INT_MAX) {
                    if (GD[i][j] > GD[i][k] + GD[k][j]) {
                        GD[i][j] = GD[i][k] + GD[k][j];
                    }
                }
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    int** G;
    int* visited;
    int* dist;
    int numG, cur;
    int** GD;
    int* Ecc;
    int R = INT_MAX;
    int D = -1;

    srand(time(NULL));
    printf("Введите кол-во вершин ");
    scanf_s("%d", &numG);

    G = (int**)malloc(numG * sizeof(int*));
    GD = (int**)malloc(numG * sizeof(int*));
    for (int i = 0; i < numG; i++) {
        G[i] = (int*)malloc(numG * sizeof(int));
        GD[i] = (int*)malloc(numG * sizeof(int));
    }

    visited = (int*)malloc(numG * sizeof(int));
    dist = (int*)malloc(numG * sizeof(int));
    Ecc = (int*)malloc(numG * sizeof(int));

    for (int i = 0; i < numG; i++) {
        visited[i] = 0;
        dist[i] = -1;
        Ecc[i] = 0;
        for (int j = i; j < numG; j++) {
            // Генерируем взвешенный граф: 0 или случайный вес 1-10
            G[i][j] = G[j][i] = (i == j ? 0 : (rand() % 2 ? 0 : (rand() % 10 + 1)));
        }
    }

    printf("Матрица смежности (весов):\n");
    for (int i = 0; i < numG; i++) {
        for (int j = 0; j < numG; j++) {
            printf("%3d", G[i][j]);
        }
        printf("\n");
    }

    printf("Введите начальную вершину: ");
    scanf_s("%d", &cur);
    if (cur < 0 || cur >= numG) {
        printf("Неверная вершина!\n");
        return 1;
    }

    printf("Порядок обхода (BFS): ");
    BFS(G, visited, numG, cur);
    printf("\n");
    BFSD(G, dist, numG, cur);

    // Вычисление матрицы кратчайших расстояний
    BFSD_matrix(G, GD, numG);

    printf("\nМатрица кратчайших расстояний:\n");
    for (int i = 0; i < numG; i++) {
        for (int j = 0; j < numG; j++) {
            if (GD[i][j] == INT_MAX) {
                printf(" INF");
            }
            else {
                printf("%4d", GD[i][j]);
            }
        }
        printf("\n");
    }

    // Вычисление эксцентриситета, радиуса и диаметра
    for (int i = 0; i < numG; i++) {
        Ecc[i] = 0;
        for (int j = 0; j < numG; j++) {
            if (GD[i][j] != INT_MAX && Ecc[i] < GD[i][j]) {
                Ecc[i] = GD[i][j];
            }
        }
        if (Ecc[i] > 0 && Ecc[i] < R) {
            R = Ecc[i];
        }
        if (Ecc[i] > D) {
            D = Ecc[i];
        }
    }

    // Корректировка радиуса для случая, когда все вершины изолированы
    if (R == INT_MAX) {
        R = 0;
    }

    printf("\nЭксцентриситеты вершин:\n");
    for (int i = 0; i < numG; i++) {
        printf("Вершина %d: %d\n", i, Ecc[i]);
    }
    printf("Радиус графа: %d\n", R);
    printf("Диаметр графа: %d\n", D);

    // Освобождение памяти
    for (int i = 0; i < numG; i++) {
        free(G[i]);
        free(GD[i]);
    }
    free(G);
    free(GD);
    free(visited);
    free(dist);
    free(Ecc);

    return 0;
}