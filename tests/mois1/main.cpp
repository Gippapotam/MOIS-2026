#include <cstdio>

const int MAX_VERTICES = 100;
const int MAX_EDGES = MAX_VERTICES * (MAX_VERTICES - 1) / 2;

bool readGraph(FILE* input, FILE* output, int& n, int& m,
               int graph[][MAX_VERTICES], int edges[][2]);
void printGraph(FILE* output, int n, int m,
                const int graph[][MAX_VERTICES], const int edges[][2]);
void dfs(int start, int n, const int graph[][MAX_VERTICES],
         int component[], int number, int order[], int& length);
void bfs(int start, int n, const int graph[][MAX_VERTICES],
         int component[], int number, int order[], int& length);
int countComponentsDFS(int n, const int graph[][MAX_VERTICES],
                       int component[], int order[]);
int countComponentsBFS(int n, const int graph[][MAX_VERTICES],
                       int component[], int order[]);
void printResult(FILE* output, const char* name, int n, int count,
                 const int component[], const int order[]);

int main() {
    FILE* output = std::fopen("output.txt", "w");
    if (output == NULL) {
        return 1;
    }

    FILE* input = std::fopen("input.txt", "r");
    if (input == NULL) {
        std::fprintf(output, "Ошибка: не удалось открыть input.txt.\n");
        std::fclose(output);
        return 1;
    }

    int n = 0, m = 0;
    int graph[MAX_VERTICES][MAX_VERTICES] = {};
    int edges[MAX_EDGES][2] = {};

    bool correct = readGraph(input, output, n, m, graph, edges);
    std::fclose(input);
    if (!correct) {
        std::fclose(output);
        return 1;
    }

    int componentDFS[MAX_VERTICES] = {};
    int componentBFS[MAX_VERTICES] = {};
    int orderDFS[MAX_VERTICES] = {};
    int orderBFS[MAX_VERTICES] = {};

    int countDFS = countComponentsDFS(n, graph, componentDFS, orderDFS);
    int countBFS = countComponentsBFS(n, graph, componentBFS, orderBFS);

    std::fprintf(output, "Лабораторная работа 1. Компоненты связности\n");
    printGraph(output, n, m, graph, edges);
    printResult(output, "DFS", n, countDFS, componentDFS, orderDFS);
    printResult(output, "BFS", n, countBFS, componentBFS, orderBFS);

    bool same = (countDFS == countBFS);
    for (int i = 0; i < n; i++) {
        if (componentDFS[i] != componentBFS[i]) {
            same = false;
        }
    }
    std::fprintf(output, "Результаты DFS и BFS совпадают: %s\n",
                 same ? "да" : "нет");
    std::fclose(output);
    return same ? 0 : 2;
}

bool readGraph(FILE* input, FILE* output, int& n, int& m,
               int graph[][MAX_VERTICES], int edges[][2]) {
    if (std::fscanf(input, "%d%d", &n, &m) != 2) {
        std::fprintf(output, "Ошибка: в первой строке нужны n и m.\n");
        return false;
    }
    if (n < 1 || n > MAX_VERTICES || m < 0 || m > n * (n - 1) / 2) {
        std::fprintf(output, "Ошибка: недопустимое число вершин или рёбер.\n");
        return false;
    }

    for (int i = 0; i < m; i++) {
        int a, b;
        if (std::fscanf(input, "%d%d", &a, &b) != 2) {
            std::fprintf(output, "Ошибка: не удалось прочитать ребро %d.\n", i + 1);
            return false;
        }
        if (a < 1 || a > n || b < 1 || b > n || a == b) {
            std::fprintf(output, "Ошибка: неверное ребро %d или петля.\n", i + 1);
            return false;
        }
        a--;
        b--;
        if (graph[a][b] != 0) {
            std::fprintf(output, "Ошибка: повторное ребро %d.\n", i + 1);
            return false;
        }
        graph[a][b] = 1;
        graph[b][a] = 1;
        edges[i][0] = a;
        edges[i][1] = b;
    }
    // После списка рёбер допускаются только пробелы и переводы строк.
    char extra;
    if (std::fscanf(input, " %c", &extra) == 1) {
        std::fprintf(output, "Ошибка: после списка рёбер есть лишние данные.\n");
        return false;
    }
    return true;
}

void printGraph(FILE* output, int n, int m,
                const int graph[][MAX_VERTICES], const int edges[][2]) {
    std::fprintf(output, "Вершин: %d\nРёбер: %d\n", n, m);
    std::fprintf(output, "Петли: нет\nПараллельные рёбра: нет\n\nСписок рёбер:\n");
    for (int i = 0; i < m; i++) {
        std::fprintf(output, "e%d = (%d, %d)\n", i + 1,
                     edges[i][0] + 1, edges[i][1] + 1);
    }

    std::fprintf(output, "\nМатрица смежности A:\n    ");
    for (int j = 0; j < n; j++) {
        std::fprintf(output, "%3d", j + 1);
    }
    std::fprintf(output, "\n");
    for (int i = 0; i < n; i++) {
        std::fprintf(output, "%3d ", i + 1);
        for (int j = 0; j < n; j++) {
            std::fprintf(output, "%3d", graph[i][j]);
        }
        std::fprintf(output, "\n");
    }

    std::fprintf(output, "\nМатрица инцидентности B (столбец j = ребро ej):\n    ");
    for (int j = 0; j < m; j++) {
        std::fprintf(output, "%3d", j + 1);
    }
    std::fprintf(output, "\n");
    for (int i = 0; i < n; i++) {
        std::fprintf(output, "%3d ", i + 1);
        for (int j = 0; j < m; j++) {
            int value = (edges[j][0] == i || edges[j][1] == i) ? 1 : 0;
            std::fprintf(output, "%3d", value);
        }
        std::fprintf(output, "\n");
    }

    std::fprintf(output, "\nСтепени вершин:\n");
    int sum = 0;
    for (int i = 0; i < n; i++) {
        int degree = 0;
        for (int j = 0; j < n; j++) {
            degree += graph[i][j];
        }
        sum += degree;
        std::fprintf(output, "%d: %d\n", i + 1, degree);
    }
    std::fprintf(output, "Сумма степеней: %d = 2 * %d\n\n", sum, m);
}

void dfs(int start, int n, const int graph[][MAX_VERTICES],
         int component[], int number, int order[], int& length) {
    int stack[MAX_VERTICES];
    int top = 0;
    stack[top] = start;
    component[start] = number;
    order[length++] = start;

    while (top >= 0) {
        int v = stack[top];
        int u = 0;
        // Ищем первого непосещённого соседа текущей вершины.
        while (u < n && (graph[v][u] == 0 || component[u] != 0)) {
            u++;
        }
        if (u < n) {
            // Переходим глубже: сохраняем новую вершину в стеке.
            component[u] = number;
            order[length++] = u;
            stack[++top] = u;
        } else {
            // Новых соседей нет: возвращаемся к предыдущей вершине.
            top--;
        }
    }
}

void bfs(int start, int n, const int graph[][MAX_VERTICES],
         int component[], int number, int order[], int& length) {
    int queue[MAX_VERTICES];
    int head = 0, tail = 0;
    queue[tail++] = start;
    component[start] = number;
    order[length++] = start;

    while (head < tail) {
        int v = queue[head++];
        for (int u = 0; u < n; u++) {
            if (graph[v][u] == 1 && component[u] == 0) {
                // Помечаем сразу, чтобы не добавить вершину повторно.
                component[u] = number;
                queue[tail++] = u;
                order[length++] = u;
            }
        }
    }
}

int countComponentsDFS(int n, const int graph[][MAX_VERTICES],
                       int component[], int order[]) {
    for (int i = 0; i < n; i++) {
        component[i] = 0;
    }
    int count = 0, length = 0;
    for (int v = 0; v < n; v++) {
        if (component[v] == 0) {
            count++;
            dfs(v, n, graph, component, count, order, length);
        }
    }
    return count;
}

int countComponentsBFS(int n, const int graph[][MAX_VERTICES],
                       int component[], int order[]) {
    for (int i = 0; i < n; i++) {
        component[i] = 0;
    }
    int count = 0, length = 0;
    for (int v = 0; v < n; v++) {
        if (component[v] == 0) {
            count++;
            bfs(v, n, graph, component, count, order, length);
        }
    }
    return count;
}

void printResult(FILE* output, const char* name, int n, int count,
                 const int component[], const int order[]) {
    std::fprintf(output, "%s: число компонент связности = %d\n", name, count);
    for (int k = 1; k <= count; k++) {
        std::fprintf(output, "Компонента %d (по возрастанию):", k);
        for (int v = 0; v < n; v++) {
            if (component[v] == k) {
                std::fprintf(output, " %d", v + 1);
            }
        }
        std::fprintf(output, "\nПорядок обхода:");
        for (int i = 0; i < n; i++) {
            if (component[order[i]] == k) {
                std::fprintf(output, " %d", order[i] + 1);
            }
        }
        std::fprintf(output, "\n");
    }
    std::fprintf(output, "\n");
}
