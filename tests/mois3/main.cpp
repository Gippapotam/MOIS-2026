#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
const int MAX = 20;
const int INF = 1000000000;
// CMake подставляет путь к тестам. При сборке вручную запускайте из папки проекта.
#ifndef LAB_TESTS_DIR
#define LAB_TESTS_DIR "tests"
#endif
// Прототипы функций
bool runTest(const string& folder, const char* name, ofstream& summary);
bool readGraph(const string& path, int graph[][MAX], int& n, int& m,
               ofstream& fout);
bool checkDistances(const string& path, int n, const int distDijkstra[],
                    const int distFloyd[], ofstream& fout);
void dijkstra(const int graph[][MAX], int n, int start,
              int dist[], int previous[], ofstream& fout);
void floydWarshall(const int graph[][MAX], int n,
                   int dist[][MAX], int next[][MAX]);
void printMatrix(const int matrix[][MAX], int n, ofstream& fout);
void printDijkstraPath(const int previous[], int finish,
                       ofstream& fout);
void printFloydPath(const int next[][MAX], int start, int finish,
                    ofstream& fout);
int main() {
    const int testCount = 10;
    const char* names[testCount] = {
        "Граф варианта 5",
        "Одна вершина",
        "Маленький граф: обход короче прямого ребра",
        "Два равноценных кратчайших пути",
        "Средний граф с циклами",
        "Несвязный граф с изолированной вершиной",
        "Цикл с нулевыми весами",
        "Большой разреженный граф с циклами",
        "Большой полный граф с циклами",
        "Критический тест: 20 вершин и максимальные веса"
    };
    const string testsDir = LAB_TESTS_DIR;
    ofstream summary(testsDir + "/summary.txt");
    if (!summary) {
        return 1;
    }
    summary << "Лабораторная работа 3. Вариант 5\n";
    summary << "Проверка алгоритмов Дейкстры и Флойда-Уоршолла\n\n";
    int passed = 0;
    for (int i = 1; i <= testCount; i++) {
        string testFolder = "test_";
        if (i < 10) {
            testFolder += "0";
        }
        testFolder += to_string(i);
        summary << testFolder << ": " << names[i - 1] << "\n";
        if (runTest(testsDir + "/" + testFolder, names[i - 1], summary)) {
            summary << "  Тест пройден\n\n";
            passed++;
        } else {
            summary << "  Тест не пройден\n\n";
        }
    }
    summary << "Пройдено: " << passed << " из " << testCount << "\n";
    summary.close();
    if (!summary || passed != testCount) {
        return 1;
    }
    return 0;
}
// Реализация функций
bool runTest(const string& folder, const char* name, ofstream& summary) {
    ofstream fout(folder + "/output.txt");
    if (!fout) {
        summary << "  Не удалось создать output.txt\n";
        return false;
    }
    int graph[MAX][MAX];
    int n, m;
    fout << "Лабораторная работа 3. Вариант 5\n";
    fout << "Тест: " << name << "\n";
    if (!readGraph(folder + "/input.txt", graph, n, m, fout)) {
        summary << "  Ошибка чтения графа, см. output.txt\n";
        return false;
    }
    summary << "  Вершин: " << n << ". Рёбер: " << m << ".\n";
    int start = 0; // Индекс 0 соответствует вершине x1
    int distDijkstra[MAX];
    int previous[MAX];
    int distFloyd[MAX][MAX];
    int next[MAX][MAX];
    fout << "Вершин: " << n << ". Рёбер: " << m << ".\n";
    fout << "Начальная вершина: x1\n\n";
    fout << "Матрица весов (INF означает отсутствие ребра):\n";
    printMatrix(graph, n, fout);
    fout << "\nАЛГОРИТМ ДЕЙКСТРЫ\n";
    dijkstra(graph, n, start, distDijkstra, previous, fout);
    fout << "\nКратчайшие пути от x1:\n";
    for (int i = 0; i < n; i++) {
        fout << "x1 -> x" << i + 1 << ": ";
        if (distDijkstra[i] == INF) {
            fout << "пути нет\n";
        } else {
            fout << "расстояние = " << distDijkstra[i];
            fout << "; путь: ";
            printDijkstraPath(previous, i, fout);
            fout << "\n";
        }
    }
    floydWarshall(graph, n, distFloyd, next);
    fout << "\nАЛГОРИТМ ФЛОЙДА-УОРШОЛЛА\n";
    fout << "Матрица кратчайших расстояний:\n";
    printMatrix(distFloyd, n, fout);
    fout << "\nКратчайшие пути от x1:\n";
    for (int i = 0; i < n; i++) {
        fout << "x1 -> x" << i + 1 << ": ";
        if (distFloyd[start][i] == INF) {
            fout << "пути нет\n";
        } else {
            fout << "расстояние = " << distFloyd[start][i];
            fout << "; путь: ";
            printFloydPath(next, start, i, fout);
            fout << "\n";
        }
    }
    bool passed = checkDistances(folder + "/expected.txt", n,
                                 distDijkstra, distFloyd[start], fout);
    if (passed) {
        fout << "\nТест пройден: оба результата совпадают с ожидаемым.\n";
    } else {
        fout << "\nТест не пройден.\n";
        summary << "  Проверьте ожидаемые и вычисленные значения в output.txt\n";
    }
    fout.close();
    return passed && fout.good();
}
bool readGraph(const string& path, int graph[][MAX], int& n, int& m,
               ofstream& fout) {
    ifstream fin(path);
    if (!fin) {
        fout << "Ошибка: не удалось открыть input.txt.\n";
        return false;
    }
    if (!(fin >> n >> m) || n < 1 || n > MAX ||
        m < 0 || m > n * (n - 1) / 2) {
        fout << "Ошибка: неверное количество вершин или рёбер.\n";
        return false;
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                graph[i][j] = 0;
            } else {
                graph[i][j] = INF;
            }
        }
    }
    for (int i = 0; i < m; i++) {
        int a, b, weight;
        if (!(fin >> a >> b >> weight) || a < 1 || a > n ||
            b < 1 || b > n || a == b || weight < 0 ||
            weight > 1000000) {
            fout << "Ошибка в строке ребра " << i + 1 << ".\n";
            return false;
        }
        a--;
        b--;
        if (graph[a][b] != INF) {
            fout << "Ошибка: ребро указано повторно.\n";
            return false;
        }
        // Неориентированное ребро записывается в обе стороны
        graph[a][b] = weight;
        graph[b][a] = weight;
    }
    string extra;
    if (fin >> extra) {
        fout << "Ошибка: лишние данные после списка рёбер.\n";
        return false;
    }
    return true;
}
bool checkDistances(const string& path, int n, const int distDijkstra[],
                    const int distFloyd[], ofstream& fout) {
    ifstream expectedFile(path);
    if (!expectedFile) {
        fout << "\nОшибка: не удалось открыть expected.txt.\n";
        return false;
    }
    fout << "\nСРАВНЕНИЕ С ОЖИДАЕМЫМИ РАССТОЯНИЯМИ\n";
    fout << "Вершина | Ожидалось | Дейкстра | Флойд-Уоршолл\n";
    bool passed = true;
    for (int i = 0; i < n; i++) {
        int expected;
        if (!(expectedFile >> expected) || expected < -1 || expected >= INF) {
            fout << "Ошибка в expected.txt для вершины x" << i + 1 << ".\n";
            return false;
        }
        // В expected.txt и в этой таблице -1 означает отсутствие пути.
        int d = distDijkstra[i];
        int f = distFloyd[i];
        if (d == INF) {
            d = -1;
        }
        if (f == INF) {
            f = -1;
        }
        fout << "x" << i + 1 << " | " << expected
             << " | " << d << " | " << f;
        if (d != expected || f != expected) {
            fout << "  <- не совпало";
            passed = false;
        }
        fout << "\n";
    }
    string extra;
    if (expectedFile >> extra) {
        fout << "Ошибка: лишние значения в expected.txt.\n";
        return false;
    }
    return passed;
}
void dijkstra(const int graph[][MAX], int n, int start,
              int dist[], int previous[], ofstream& fout) {
    bool used[MAX];
    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        previous[i] = -1;
        used[i] = false;
    }
    dist[start] = 0;
    fout << "Метки после обработки выбранной вершины:\n";
    fout << "Step Vertex";
    for (int i = 0; i < n; i++) {
        fout << setw(10) << i + 1;
    }
    fout << "\n";
    for (int step = 0; step < n; step++) {
        int vertex = -1;
        for (int i = 0; i < n; i++) {
            if (!used[i]) {
                if (vertex == -1 || dist[i] < dist[vertex]) {
                    vertex = i;
                }
            }
        }
        if (vertex == -1 || dist[vertex] == INF) {
            break;
        }
        used[vertex] = true;
        for (int i = 0; i < n; i++) {
            if (!used[i] && graph[vertex][i] != INF) {
                int newDistance = dist[vertex] + graph[vertex][i];
                if (newDistance < dist[i]) {
                    dist[i] = newDistance;
                    previous[i] = vertex;
                }
            }
        }
        fout << setw(4) << step + 1 << setw(7) << vertex + 1;
        for (int i = 0; i < n; i++) {
            if (dist[i] == INF) {
                fout << setw(10) << "INF";
            } else {
                fout << setw(10) << dist[i];
            }
        }
        fout << "\n";
    }
}
void floydWarshall(const int graph[][MAX], int n,
                   int dist[][MAX], int next[][MAX]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            dist[i][j] = graph[i][j];
            if (graph[i][j] == INF) {
                next[i][j] = -1;
            } else {
                next[i][j] = j;
            }
        }
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    int newDistance = dist[i][k] + dist[k][j];
                    if (newDistance < dist[i][j]) {
                        dist[i][j] = newDistance;
                        next[i][j] = next[i][k];
                    }
                }
            }
        }
    }
}
void printMatrix(const int matrix[][MAX], int n, ofstream& fout) {
    fout << "      ";
    for (int i = 0; i < n; i++) {
        fout << setw(10) << i + 1;
    }
    fout << "\n";
    for (int i = 0; i < n; i++) {
        fout << setw(4) << i + 1 << " |";
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == INF) {
                fout << setw(10) << "INF";
            } else {
                fout << setw(10) << matrix[i][j];
            }
        }
        fout << "\n";
    }
}
void printDijkstraPath(const int previous[], int finish,
                       ofstream& fout) {
    int path[MAX];
    int count = 0;
    int vertex = finish;
    while (vertex != -1) {
        path[count] = vertex;
        count++;
        vertex = previous[vertex];
    }
    for (int i = count - 1; i >= 0; i--) {
        fout << "x" << path[i] + 1;
        if (i > 0) {
            fout << " -> ";
        }
    }
}
void printFloydPath(const int next[][MAX], int start, int finish,
                    ofstream& fout) {
    int vertex = start;
    fout << "x" << vertex + 1;
    while (vertex != finish) {
        vertex = next[vertex][finish];
        fout << " -> x" << vertex + 1;
    }
}