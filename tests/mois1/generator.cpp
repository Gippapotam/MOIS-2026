#include <cstdio>
#include <cstdlib>

const int MAX_VERTICES = 100;
const int MAX_EDGES = MAX_VERTICES * (MAX_VERTICES - 1) / 2;

bool readParameters(FILE* input, FILE* log, int& nMin, int& nMax,
                    int& mMin, int& mMax, int& seed);
void generateGraph(int n, int m, int graph[][MAX_VERTICES]);
bool saveGraph(int n, int m, const int graph[][MAX_VERTICES]);

int main() {
    FILE* log = std::fopen("generator_log.txt", "w");
    if (log == NULL) {
        return 1;
    }
    FILE* input = std::fopen("generator_params.txt", "r");
    if (input == NULL) {
        std::fprintf(log, "Ошибка: нет файла generator_params.txt.\n");
        std::fclose(log);
        return 1;
    }

    int nMin, nMax, mMin, mMax, seed;
    bool correct = readParameters(input, log, nMin, nMax, mMin, mMax, seed);
    std::fclose(input);
    if (!correct) {
        std::fclose(log);
        return 1;
    }

    std::srand(seed);
    int n = nMin + std::rand() % (nMax - nMin + 1);
    int m = mMin + std::rand() % (mMax - mMin + 1);
    int graph[MAX_VERTICES][MAX_VERTICES] = {};
    generateGraph(n, m, graph);

    if (!saveGraph(n, m, graph)) {
        std::fprintf(log, "Ошибка: не удалось сохранить файлы графа.\n");
        std::fclose(log);
        return 1;
    }
    std::fprintf(log, "Граф неориентированный, невзвешенный, без петель.\n");
    std::fprintf(log, "Вершин: %d\nРёбер: %d\nSeed: %d\n", n, m, seed);
    std::fprintf(log, "Созданы input.txt и adjacency.txt.\n");
    std::fclose(log);
    return 0;
}

bool readParameters(FILE* input, FILE* log, int& nMin, int& nMax,
                    int& mMin, int& mMax, int& seed) {
    char directed, weighted, loops;
    int read = std::fscanf(input, " %c %c %c%d%d%d%d%d",
                           &directed, &weighted, &loops,
                           &nMin, &nMax, &mMin, &mMax, &seed);
    if (read != 8) {
        std::fprintf(log, "Ошибка: неверный формат параметров.\n");
        return false;
    }
    // Для лабораторной работы 1 используется только тип 000.
    if (directed != '0' || weighted != '0' || loops != '0') {
        std::fprintf(log, "Ошибка: эта версия генератора поддерживает тип 000.\n");
        return false;
    }
    if (nMin < 1 || nMax > MAX_VERTICES || nMin > nMax ||
        mMin < 0 || mMin > mMax || mMax > nMin * (nMin - 1) / 2 || seed < 0) {
        std::fprintf(log, "Ошибка: недопустимые границы или seed.\n");
        return false;
    }
    char extra;
    if (std::fscanf(input, " %c", &extra) == 1) {
        std::fprintf(log, "Ошибка: лишние данные после параметров.\n");
        return false;
    }
    return true;
}

void generateGraph(int n, int m, int graph[][MAX_VERTICES]) {
    int pairs[MAX_EDGES][2];
    int count = 0;
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            pairs[count][0] = a;
            pairs[count][1] = b;
            count++;
        }
    }

    // Выбираем m разных пар, перемещая выбранную пару в начало.
    for (int i = 0; i < m; i++) {
        int j = i + std::rand() % (count - i);
        for (int k = 0; k < 2; k++) {
            int temp = pairs[i][k];
            pairs[i][k] = pairs[j][k];
            pairs[j][k] = temp;
        }
        int a = pairs[i][0];
        int b = pairs[i][1];
        graph[a][b] = 1;
        graph[b][a] = 1;
    }
}

bool saveGraph(int n, int m, const int graph[][MAX_VERTICES]) {
    FILE* edges = std::fopen("input.txt", "w");
    if (edges == NULL) {
        return false;
    }
    std::fprintf(edges, "%d %d\n", n, m);
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            if (graph[a][b] == 1) {
                std::fprintf(edges, "%d %d\n", a + 1, b + 1);
            }
        }
    }
    std::fclose(edges);

    FILE* matrix = std::fopen("adjacency.txt", "w");
    if (matrix == NULL) {
        return false;
    }
    std::fprintf(matrix, "%d\n", n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            std::fprintf(matrix, "%d%c", graph[i][j], j + 1 == n ? '\n' : ' ');
        }
    }
    std::fclose(matrix);
    return true;
}
