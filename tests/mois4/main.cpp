#include <fstream>
#include <string>
using namespace std;

// Прототипы функций
int runGraph(const string &input, const string &output,
             int &sumPrim, int &sumKruskal);
bool readGraph(ifstream &fin, ofstream &fout,
               int &n, int &m, int edges[][3]);
void writeGraph(ofstream &fout, int n, int m,
                const int edges[][3]);
int prim(int n, int m, const int edges[][3],
         int tree[][3], int &sum);
void sortEdges(int m, int edges[][3]);
int kruskal(int n, int m, int edges[][3],
            int tree[][3], int &sum);
void writeTree(ofstream &fout, const char name[],
               int n, int count, const int tree[][3], int sum);

int main() {
#ifdef LAB4_TEST_DIR
    const string testDir = LAB4_TEST_DIR;
#else
    const string testDir = "tests";
#endif
    const char *folders[10] = {
        "01_variant5", "02_single_vertex", "03_single_edge",
        "04_triangle", "05_equal_weights", "06_tree", "07_medium",
        "08_disconnected", "09_duplicate_edge", "10_critical"
    };
    const int expectedStatus[10] = {0, 0, 0, 0, 0, 0, 0, 2, 3, 0};
    const int expectedWeight[10] = {9, 0, 7, 5, 3, 14, 45, 0, 0, 24999675};
    ofstream summary((testDir + "/summary.txt").c_str());
    if (!summary) {
        return 1;
    }

    int passed = 0;
    for (int i = 0; i < 10; i++) {
        string folder = testDir + "/" + folders[i];
        int sumPrim = 0, sumKruskal = 0;
        int status = runGraph(folder + "/input.txt", folder + "/output.txt",
                              sumPrim, sumKruskal);
        bool ok = status == expectedStatus[i];
        summary << folders[i] << ": ";
        if (expectedStatus[i] == 0) {
            ok = ok && sumPrim == expectedWeight[i]
                    && sumKruskal == expectedWeight[i];
            summary << "ожидаемый вес " << expectedWeight[i]
                    << ", Прим " << sumPrim
                    << ", Крускаль " << sumKruskal << ". ";
        }
        summary << (ok ? "PASS" : "FAIL") << "\n";
        if (!ok) {
            summary << "  Ожидаемый код: " << expectedStatus[i]
                    << ", полученный: " << status << "\n";
        } else {
            passed++;
        }
    }
    summary << "\nПройдено тестов: " << passed << " из 10.\n";
    summary.close();
    return passed == 10 && summary ? 0 : 1;
}

// Реализация функций
// Коды результата: 0 — успех; 1 — ошибка файла или алгоритма;
// 2 — граф несвязный; 3 — неверные входные данные.
int runGraph(const string &input, const string &output,
             int &sumPrim, int &sumKruskal) {
    ofstream fout(output.c_str());
    if (!fout.is_open()) {
        return 1;
    }

    ifstream fin(input.c_str());
    if (!fin.is_open()) {
        fout << "Ошибка: не удалось открыть input.txt.\n";
        return 1;
    }

    int n, m;
    int edges[325][3];
    int tree[26][3];

    if (!readGraph(fin, fout, n, m, edges)) {
        fout.close();
        return fout ? 3 : 1;
    }
    fin.close();

    fout << "Лабораторная работа 4. Вариант 5.\n\n";
    writeGraph(fout, n, m, edges);

    int countPrim = prim(n, m, edges, tree, sumPrim);
    writeTree(fout, "Алгоритм Прима", n, countPrim, tree, sumPrim);

    int countKruskal = kruskal(n, m, edges, tree, sumKruskal);
    writeTree(fout, "Алгоритм Крускаля", n,
              countKruskal, tree, sumKruskal);

    if (countPrim == n - 1 && countKruskal == n - 1) {
        if (sumPrim == sumKruskal) {
            fout << "Веса минимальных остовных деревьев совпадают.\n";
        } else {
            fout << "Ошибка: веса полученных деревьев различаются.\n";
            return 1;
        }
    } else {
        fout << "Граф несвязный. Остовного дерева всего графа нет.\n";
        fout.close();
        return fout ? 2 : 1;
    }

    fout.close();
    return fout ? 0 : 1;
}

bool readGraph(ifstream &fin, ofstream &fout,
               int &n, int &m, int edges[][3]) {
    if (!(fin >> n >> m)) {
        fout << "Ошибка: не удалось прочитать n и m.\n";
        return false;
    }
    if (n < 1 || n > 26 || m < 0 || m > n * (n - 1) / 2) {
        fout << "Ошибка: недопустимое количество вершин или рёбер.\n";
        return false;
    }

    for (int i = 0; i < m; i++) {
        char a, b;
        int weight;
        if (!(fin >> a >> b >> weight)) {
            fout << "Ошибка: не удалось прочитать ребро " << i + 1 << ".\n";
            return false;
        }

        int u = a - 'a';
        int v = b - 'a';
        if (u < 0 || u >= n || v < 0 || v >= n || u == v ||
            weight < 1 || weight > 1000000) {
            fout << "Ошибка: неверные данные ребра " << i + 1 << ".\n";
            return false;
        }

        for (int j = 0; j < i; j++) {
            if ((edges[j][0] == u && edges[j][1] == v) ||
                (edges[j][0] == v && edges[j][1] == u)) {
                fout << "Ошибка: ребро " << i + 1 << " повторяется.\n";
                return false;
            }
        }

        edges[i][0] = u;
        edges[i][1] = v;
        edges[i][2] = weight;
    }
    return true;
}

void writeGraph(ofstream &fout, int n, int m,
                const int edges[][3]) {
    fout << "Исходный граф\n";
    fout << "Количество вершин: " << n << "\n";
    fout << "Количество рёбер: " << m << "\n";
    for (int i = 0; i < m; i++) {
        fout << char('a' + edges[i][0]) << " "
             << char('a' + edges[i][1]) << " "
             << edges[i][2] << "\n";
    }
    fout << "\n";
}

int prim(int n, int m, const int edges[][3],
         int tree[][3], int &sum) {
    bool used[26] = {false};
    used[0] = true; // Начинаем с вершины a
    int count = 0;
    sum = 0;

    while (count < n - 1) {
        int best = -1;
        for (int i = 0; i < m; i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            // Ровно одна вершина ребра должна входить в дерево
            if (used[u] != used[v]) {
                if (best == -1 || edges[i][2] < edges[best][2]) {
                    best = i;
                }
            }
        }

        if (best == -1) {
            break; // Нет ребра к новой вершине
        }

        for (int j = 0; j < 3; j++) {
            tree[count][j] = edges[best][j];
        }
        used[edges[best][0]] = true;
        used[edges[best][1]] = true;
        sum += edges[best][2];
        count++;
    }
    return count;
}

void sortEdges(int m, int edges[][3]) {
    // Сортировка пузырьком по возрастанию веса
    for (int i = 0; i < m - 1; i++) {
        for (int j = 0; j < m - 1 - i; j++) {
            if (edges[j][2] > edges[j + 1][2]) {
                for (int k = 0; k < 3; k++) {
                    int temp = edges[j][k];
                    edges[j][k] = edges[j + 1][k];
                    edges[j + 1][k] = temp;
                }
            }
        }
    }
}

int kruskal(int n, int m, int edges[][3],
            int tree[][3], int &sum) {
    sortEdges(m, edges);
    int component[26];
    for (int i = 0; i < n; i++) {
        component[i] = i;
    }

    int count = 0;
    sum = 0;
    for (int i = 0; i < m && count < n - 1; i++) {
        int u = edges[i][0];
        int v = edges[i][1];
        if (component[u] != component[v]) {
            for (int j = 0; j < 3; j++) {
                tree[count][j] = edges[i][j];
            }
            sum += edges[i][2];
            count++;

            // Объединяем две компоненты без рекурсии
            int oldComponent = component[v];
            int newComponent = component[u];
            for (int j = 0; j < n; j++) {
                if (component[j] == oldComponent) {
                    component[j] = newComponent;
                }
            }
        }
    }
    return count;
}

void writeTree(ofstream &fout, const char name[],
               int n, int count, const int tree[][3], int sum) {
    fout << name << "\n";
    if (count != n - 1) {
        fout << "Минимальное остовное дерево не найдено: граф несвязный.\n\n";
        return;
    }
    for (int i = 0; i < count; i++) {
        fout << char('a' + tree[i][0]) << " "
             << char('a' + tree[i][1]) << " "
             << tree[i][2] << "\n";
    }
    fout << "Количество рёбер дерева: " << count << "\n";
    fout << "Общий вес дерева: " << sum << "\n\n";
}
