#include <fstream>
#include <string>
using namespace std;

const int MAX = 26;

bool readGraph(ifstream& fin, int graph[][MAX], int& n, int& m);
void buildReachability(const int graph[][MAX], int reach[][MAX], int n);
int findComponents(const int reach[][MAX], int component[], int n);
void writeResult(ofstream& fout, const int reach[][MAX],
                 const int component[], int n, int m, int count);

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
    int reach[MAX][MAX] = {};
    int component[MAX] = {};
    int n, m;

    if (!readGraph(fin, graph, n, m)) {
        fout << "Ошибка: неверные данные в входной файл.\n";
        return false;
    }

    buildReachability(graph, reach, n);
    int count = findComponents(reach, component, n);
    writeResult(fout, reach, component, n, m, count);

    fout.close();
    return !fout.fail();
}

bool readGraph(ifstream& fin, int graph[][MAX], int& n, int& m) {
    if (!(fin >> n >> m)) {
        return false;
    }
    if (n < 1 || n > MAX || m < 0 || m > n * (n - 1)) {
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
    }
    return true;
}

void buildReachability(const int graph[][MAX], int reach[][MAX], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            reach[i][j] = graph[i][j];
        }
        reach[i][i] = 1;
    }

    // Алгоритм Уоршелла: k является промежуточной вершиной.
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (reach[i][k] == 1 && reach[k][j] == 1) {
                    reach[i][j] = 1;
                }
            }
        }
    }
}

int findComponents(const int reach[][MAX], int component[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (component[i] == 0) {
            count++;
            for (int j = 0; j < n; j++) {
                if (reach[i][j] == 1 && reach[j][i] == 1) {
                    component[j] = count;
                }
            }
        }
    }
    return count;
}

void writeResult(ofstream& fout, const int reach[][MAX],
                 const int component[], int n, int m, int count) {
    fout << "Задание 1. Компоненты сильной связности\n";
    fout << "Вершин: " << n << ", дуг: " << m << "\n";
    fout << "Количество компонент сильной связности: " << count << "\n";

    for (int k = 1; k <= count; k++) {
        fout << "Компонента " << k << ":";
        for (int i = 0; i < n; i++) {
            if (component[i] == k) {
                fout << " " << char('a' + i);
            }
        }
        fout << "\n";
    }

    fout << "\nМатрица достижимости:\n  ";
    for (int i = 0; i < n; i++) {
        fout << char('a' + i) << " ";
    }
    fout << "\n";
    for (int i = 0; i < n; i++) {
        fout << char('a' + i) << " ";
        for (int j = 0; j < n; j++) {
            fout << reach[i][j] << " ";
        }
        fout << "\n";
    }
}
