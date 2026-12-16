#include <fstream>
#include <string>
using namespace std;

const int MAX = 26;
const int MAX_EDGES = MAX * (MAX - 1) / 2;
const int MAX_BLOCKS = MAX;

bool readGraph(ifstream& fin, int graph[][MAX], int& n, int& m);
void extractBlock(int edgeFrom[], int edgeTo[], int& edgeTop,
                  int parent, int vertex, bool blocks[][MAX], int& count);
void findBlocks(const int graph[][MAX], int n, bool articulation[],
                bool bridges[][MAX], bool blocks[][MAX], int& count);
void writeResult(ofstream& fout, int n, int m,
                 const bool articulation[], const bool bridges[][MAX],
                 const bool blocks[][MAX], int count);

bool solve(const string& input, const string& output);
bool sameAnswer(const string& output, const string& expected);

int main() {
    const string folder = DATA_DIR;
    ofstream summary(folder + "results/summary.txt");
    if (!summary) return 1;
    int passed = 0;
    for (int i = 1; i <= 10; i++) {
        string name = (i < 10 ? "0" : "") + to_string(i) + ".txt";
        string input = folder + "tests/" + name;
        string output = folder + "results/" + name;
        string expected = folder + "expected/" + name;
        summary << "Тест " << i << ": ";
        if (!solve(input, output)) {
            summary << "ошибка чтения данных или записи результата\n";
        } else if (!sameAnswer(output, expected)) {
            summary << "ответ отличается или отсутствует эталон\n";
        } else {
            summary << "пройден\n";
            passed++;
        }
    }
    summary << "Пройдено: " << passed << "/10\n";
    return passed == 10 ? 0 : 1;
}

bool sameAnswer(const string& output, const string& expected) {
    ifstream actual(output), reference(expected);
    if (!actual || !reference) return false;
    string a, b;
    while (reference >> b) {
        if (!(actual >> a) || a != b) return false;
    }
    return reference.eof() && !(actual >> a) && actual.eof();
}

bool solve(const string& input, const string& output) {
    ofstream fout(output);
    if (!fout) {
        return false;
    }

    ifstream fin(input);
    if (!fin) {
        fout << "Ошибка: не удалось открыть входной файл.\n";
        return false;
    }

    int graph[MAX][MAX] = {};
    bool articulation[MAX] = {};
    bool bridges[MAX][MAX] = {};
    bool blocks[MAX_BLOCKS][MAX] = {};
    int n, m;

    if (!readGraph(fin, graph, n, m)) {
        fout << "Ошибка: неверные данные в входной файл.\n";
        return false;
    }

    int count = 0;
    findBlocks(graph, n, articulation, bridges, blocks, count);
    writeResult(fout, n, m, articulation, bridges, blocks, count);

    fout.close();
    return !fout.fail();
}

bool readGraph(ifstream& fin, int graph[][MAX], int& n, int& m) {
    if (!(fin >> n >> m)) {
        return false;
    }
    if (n < 1 || n > MAX || m < 0 || m > n * (n - 1) / 2) {
        return false;
    }

    for (int i = 0; i < m; i++) {
        char from, to;
        if (!(fin >> from >> to)) {
            return false;
        }
        int u = from - 'a';
        int v = to - 'a';
        if (u < 0 || u >= n || v < 0 || v >= n || u == v) {
            return false;
        }
        if (graph[u][v] == 1) {
            return false;
        }
        graph[u][v] = 1;
        graph[v][u] = 1;
    }
    return true;
}

void extractBlock(int edgeFrom[], int edgeTo[], int& edgeTop,
                  int parent, int vertex, bool blocks[][MAX], int& count) {
    int u, v;
    do {
        u = edgeFrom[edgeTop];
        v = edgeTo[edgeTop];
        edgeTop--;
        blocks[count][u] = true;
        blocks[count][v] = true;
    } while (u != parent || v != vertex);
    count++;
}

void findBlocks(const int graph[][MAX], int n, bool articulation[],
                bool bridges[][MAX], bool blocks[][MAX], int& count) {
    int tin[MAX], low[MAX], parent[MAX];
    int nextVertex[MAX] = {};
    int children[MAX] = {};
    int vertexStack[MAX];
    int edgeFrom[MAX_EDGES], edgeTo[MAX_EDGES];
    int edgeTop = -1;
    int timer = 0;

    for (int i = 0; i < n; i++) {
        tin[i] = -1;
        parent[i] = -1;
    }

    for (int start = 0; start < n; start++) {
        if (tin[start] != -1) {
            continue;
        }

        int top = 0;
        vertexStack[top] = start;
        tin[start] = low[start] = timer++;

        while (top >= 0) {
            int v = vertexStack[top];
            int u = nextVertex[v];
            while (u < n && graph[v][u] == 0) {
                u++;
            }

            if (u < n) {
                nextVertex[v] = u + 1;
                if (u == parent[v]) {
                    continue;
                }

                if (tin[u] == -1) {
                    // Ребро дерева обхода: переходим к новой вершине.
                    edgeTop++;
                    edgeFrom[edgeTop] = v;
                    edgeTo[edgeTop] = u;
                    parent[u] = v;
                    children[v]++;
                    tin[u] = low[u] = timer++;
                    top++;
                    vertexStack[top] = u;
                } else if (tin[u] < tin[v]) {
                    // Обратное ребро к предку тоже входит в стек ребер.
                    edgeTop++;
                    edgeFrom[edgeTop] = v;
                    edgeTo[edgeTop] = u;
                    if (tin[u] < low[v]) {
                        low[v] = tin[u];
                    }
                }
            } else {
                // Соседи закончились: возвращаемся к родителю.
                top--;
                int p = parent[v];
                if (p == -1) {
                    if (children[v] > 1) {
                        articulation[v] = true;
                    }
                    if (children[v] == 0) {
                        blocks[count][v] = true;
                        count++;
                    }
                } else {
                    if (low[v] < low[p]) {
                        low[p] = low[v];
                    }
                    if (low[v] > tin[p]) {
                        bridges[p][v] = bridges[v][p] = true;
                    }
                    if (low[v] >= tin[p]) {
                        if (parent[p] != -1) {
                            articulation[p] = true;
                        }
                        extractBlock(edgeFrom, edgeTo, edgeTop,
                                     p, v, blocks, count);
                    }
                }
            }
        }
    }
}

void writeResult(ofstream& fout, int n, int m,
                 const bool articulation[], const bool bridges[][MAX],
                 const bool blocks[][MAX], int count) {
    fout << "Задание 2. Компоненты двусвязности\n";
    fout << "Вершин: " << n << ", ребер: " << m << "\n";

    fout << "Точки сочленения:";
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (articulation[i]) {
            fout << " " << char('a' + i);
            found = true;
        }
    }
    if (!found) {
        fout << " нет";
    }
    fout << "\nМосты:";
    found = false;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (bridges[i][j]) {
                fout << " (" << char('a' + i) << "," << char('a' + j) << ")";
                found = true;
            }
        }
    }
    if (!found) {
        fout << " нет";
    }
    fout << "\nКоличество компонент двусвязности: " << count << "\n";

    for (int k = 0; k < count; k++) {
        fout << "Блок " << k + 1 << ":";
        for (int i = 0; i < n; i++) {
            if (blocks[k][i]) {
                fout << " " << char('a' + i);
            }
        }
        fout << "\n";
    }
}
