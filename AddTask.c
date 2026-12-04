#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define MAX_VERTICES 10

void generateAdjacencyMatrix(int matrix[MAX_VERTICES][MAX_VERTICES], int n, float probability) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = 0;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            float r = (float)rand() / (float)RAND_MAX;

            if (r < probability) {
                matrix[i][j] = 1;
                matrix[j][i] = 1;
            }
        }
    }
}

void printMatrix(int matrix[MAX_VERTICES][MAX_VERTICES], int n) {
    printf("    ");

    for (int i = 0; i < n; i++) {
        printf("%2d ", i);
    }

    printf("\n");

    for (int i = 0; i < n; i++) {
        printf("%2d: ", i);

        for (int j = 0; j < n; j++) {
            printf("%2d ", matrix[i][j]);
        }

        printf("\n");
    }
}

void dfsRecursiveMatrix(int matrix[MAX_VERTICES][MAX_VERTICES],
    int n, int v, int visited[],
    int result[], int* resIndex) {

    visited[v] = 1;
    result[(*resIndex)++] = v;

    for (int w = 0; w < n; w++) {
        if (matrix[v][w] == 1 && !visited[w]) {
            dfsRecursiveMatrix(matrix, n, w, visited, result, resIndex);
        }
    }
}

void startDfsRecursiveMatrix(int matrix[MAX_VERTICES][MAX_VERTICES], int n) {
    int visited[MAX_VERTICES] = { 0 };
    int result[MAX_VERTICES];
    int resIndex = 0;

    printf("Порядок обхода (DFS рекурсивный, матрица): ");

    for (int v = 0; v < n; v++) {
        if (!visited[v]) {
            dfsRecursiveMatrix(matrix, n, v, visited, result, &resIndex);
        }
    }

    for (int i = 0; i < resIndex; i++) {
        printf("%d ", result[i]);
    }

    printf("\n");
}

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} AdjList;

void matrixToAdjList(int matrix[MAX_VERTICES][MAX_VERTICES],
    int n, AdjList adjList[]) {

    for (int i = 0; i < n; i++) {
        adjList[i].head = NULL;
    }

    for (int i = 0; i < n; i++) {
        for (int j = n - 1; j >= 0; j--) {
            if (matrix[i][j] == 1) {
                Node* newNode = (Node*)malloc(sizeof(Node));

                if (newNode == NULL) {
                    printf("Ошибка выделения памяти!\n");
                    exit(1);
                }

                newNode->vertex = j;
                newNode->next = adjList[i].head;
                adjList[i].head = newNode;
            }
        }
    }
}

void printAdjList(AdjList adjList[], int n) {
    printf("\nСписки смежности графа:\n");

    for (int i = 0; i < n; i++) {
        printf("%d: ", i);

        Node* temp = adjList[i].head;

        if (temp == NULL) {
            printf("нет смежных вершин");
        }

        while (temp != NULL) {
            printf("%d", temp->vertex);

            if (temp->next != NULL) {
                printf(" -> ");
            }

            temp = temp->next;
        }

        printf("\n");
    }
}

void dfsRecursiveList(AdjList adjList[], int v,
    int visited[], int result[], int* resIndex) {

    visited[v] = 1;
    result[(*resIndex)++] = v;

    Node* temp = adjList[v].head;

    while (temp != NULL) {
        int w = temp->vertex;

        if (!visited[w]) {
            dfsRecursiveList(adjList, w, visited, result, resIndex);
        }

        temp = temp->next;
    }
}

void startDfsRecursiveList(AdjList adjList[], int n) {
    int visited[MAX_VERTICES] = { 0 };
    int result[MAX_VERTICES];
    int resIndex = 0;

    printf("Порядок обхода (DFS рекурсивный, списки): ");

    for (int v = 0; v < n; v++) {
        if (!visited[v]) {
            dfsRecursiveList(adjList, v, visited, result, &resIndex);
        }
    }

    for (int i = 0; i < resIndex; i++) {
        printf("%d ", result[i]);
    }

    printf("\n");
}

void dfsIterativeMatrix(int matrix[MAX_VERTICES][MAX_VERTICES],
    int n) {
    int visited[MAX_VERTICES] = { 0 };
    int stack[MAX_VERTICES * MAX_VERTICES];
    int top = -1;

    printf("Порядок обхода (DFS итеративный, матрица): ");
    for (int s = 0; s < n; s++) {
        if (visited[s]) {
            continue;
        }
        stack[++top] = s;
        while (top >= 0) {
            int v = stack[top--];
            if (!visited[v]) {
                visited[v] = 1;
                printf("%d ", v);
                for (int w = n - 1; w >= 0; w--) {
                    if (matrix[v][w] == 1 && !visited[w]) {
                        stack[++top] = w;
                    }
                }
            }
        }
    }

    printf("\n");
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    int n;
    float probability = 0.4f;

    printf("Введите количество вершин графа (от 1 до %d): ", MAX_VERTICES);

    if (scanf_s("%d", &n) != 1 || n < 1 || n > MAX_VERTICES) {
        printf("Ошибка! Введите целое число от 1 до %d.\n", MAX_VERTICES);
        return 1;
    }

    int matrix[MAX_VERTICES][MAX_VERTICES];

    printf("\nзадание 1.1: Генерация матрицы смежности\n");

    generateAdjacencyMatrix(matrix, n, probability);
    printMatrix(matrix, n);

    printf("\nзадание 1.2: Рекурсивный DFS (матрица)\n");

    startDfsRecursiveMatrix(matrix, n);

    printf("\nзадание 1.3: Рекурсивный DFS (списки смежности)\n");

    AdjList adjList[MAX_VERTICES];

    matrixToAdjList(matrix, n, adjList);

    printAdjList(adjList, n);

    startDfsRecursiveList(adjList, n);

    for (int i = 0; i < n; i++) {
        Node* current = adjList[i].head;

        while (current != NULL) {
            Node* next = current->next;
            free(current);
            current = next;
        }
    }

    printf("\nЗадание 2: Нерекурсивный DFS (матрица)\n");

    dfsIterativeMatrix(matrix, n);

    return 0;
}
