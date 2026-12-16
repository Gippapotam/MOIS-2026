#include <fstream>

using namespace std;

const int MAX_V = 30;
const int MAX_CYCLE = MAX_V * (MAX_V - 1) / 2 + 1;

// Прототипы функций
bool readGraph(const char* fileName, int& n, int& m,
               int graph[][MAX_V]);
void calculateDegrees(int n, const int graph[][MAX_V], int degree[]);
bool isConnected(int n, const int graph[][MAX_V]);
bool hasEulerCycle(int n, int m, const int graph[][MAX_V],
                   const int degree[]);
void findEulerCycle(int n, const int graph[][MAX_V],
                    int cycle[], int& length);
bool checkDirac(int n, const int degree[]);
bool findHamiltonCycle(int n, const int graph[][MAX_V], int cycle[]);
void printCycle(ofstream& output, const int cycle[],
                int length, bool letters);

int main() {
    int n1 = 0, m1 = 0, n2 = 0, m2 = 0;
    int graph1[MAX_V][MAX_V] = {};
    int graph2[MAX_V][MAX_V] = {};
    int degree1[MAX_V] = {}, degree2[MAX_V] = {};
    int eulerCycle[MAX_CYCLE] = {};
    int hamiltonCycle[MAX_V + 1] = {};
    int length = 0;

    ofstream output("output.txt");
    if (!output.is_open()) {
        return 1;
    }

    if (!readGraph("g1.txt", n1, m1, graph1)) {
        output << "Ошибка: не удалось прочитать g1.txt.\n";
        output << "Проверьте расположение и формат файла.\n";
        return 1;
    }
    if (!readGraph("g2.txt", n2, m2, graph2)) {
        output << "Ошибка: не удалось прочитать g2.txt.\n";
        output << "Проверьте расположение и формат файла.\n";
        return 1;
    }

    calculateDegrees(n1, graph1, degree1);
    calculateDegrees(n2, graph2, degree2);

    output << "Лабораторная работа 2. Вариант 5\n\n";
    output << "Граф G1\n";
    output << "Количество вершин: " << n1 << "\n";
    output << "Количество ребер: " << m1 << "\n";
    output << "Степени вершин:\n";
    for (int i = 0; i < n1; i++) {
        output << i + 1 << ": " << degree1[i] << "\n";
    }
    output << "Связность: ";
    if (isConnected(n1, graph1)) {
        output << "граф связный\n";
    } else {
        output << "граф несвязный\n";
    }

    if (hasEulerCycle(n1, m1, graph1, degree1)) {
        findEulerCycle(n1, graph1, eulerCycle, length);
        output << "Эйлеров цикл существует.\n";
        output << "Эйлеров цикл: ";
        printCycle(output, eulerCycle, length, false);
    } else {
        output << "Эйлеров цикл не существует.\n";
    }

    output << "\nГраф G2\n";
    output << "Количество вершин: " << n2 << "\n";
    output << "Количество ребер: " << m2 << "\n";
    output << "Степени вершин:\n";
    for (int i = 0; i < n2; i++) {
        output << char('a' + i) << ": " << degree2[i] << "\n";
    }
    output << "Условие Дирака: ";
    if (checkDirac(n2, degree2)) {
        output << "выполняется\n";
    } else {
        output << "не выполняется\n";
    }

    if (findHamiltonCycle(n2, graph2, hamiltonCycle)) {
        output << "Гамильтонов цикл существует.\n";
        output << "Гамильтонов цикл: ";
        printCycle(output, hamiltonCycle, n2 + 1, true);
    } else {
        output << "Гамильтонов цикл не существует.\n";
    }

    output.close();
    if (!output) {
        return 1;
    }
    return 0;
}

// Реализация функций
bool readGraph(const char* fileName, int& n, int& m,
               int graph[][MAX_V]) {
    ifstream input(fileName);
    if (!input.is_open() || !(input >> n >> m)) {
        return false;
    }
    if (n < 1 || n > MAX_V || m < 0 || m > n * (n - 1) / 2) {
        return false;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = 0;
        }
    }
    for (int i = 0; i < m; i++) {
        int u, v;
        if (!(input >> u >> v)) {
            return false;
        }
        if (u < 1 || u > n || v < 1 || v > n || u == v) {
            return false;
        }
        u--;
        v--;
        if (graph[u][v] != 0) {
            return false;
        }
        graph[u][v] = 1;
        graph[v][u] = 1;
    }
    return true;
}

void calculateDegrees(int n, const int graph[][MAX_V], int degree[]) {
    for (int i = 0; i < n; i++) {
        degree[i] = 0;
        for (int j = 0; j < n; j++) {
            degree[i] += graph[i][j];
        }
    }
}

bool isConnected(int n, const int graph[][MAX_V]) {
    bool visited[MAX_V] = {};
    int queue[MAX_V] = {};
    int head = 0, tail = 0;

    queue[tail++] = 0;
    visited[0] = true;
    while (head < tail) {
        int v = queue[head++];
        for (int i = 0; i < n; i++) {
            if (graph[v][i] != 0 && !visited[i]) {
                visited[i] = true;
                queue[tail++] = i;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            return false;
        }
    }
    return true;
}

bool hasEulerCycle(int n, int m, const int graph[][MAX_V],
                   const int degree[]) {
    if (m == 0 || !isConnected(n, graph)) {
        return false;
    }
    for (int i = 0; i < n; i++) {
        if (degree[i] % 2 != 0) {
            return false;
        }
    }
    return true;
}

void findEulerCycle(int n, const int graph[][MAX_V],
                    int cycle[], int& length) {
    int temp[MAX_V][MAX_V] = {};
    int stack[MAX_CYCLE] = {};
    int top = 0;
    length = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            temp[i][j] = graph[i][j];
        }
    }
    stack[0] = 0;
    while (top >= 0) {
        int v = stack[top];
        int next = -1;
        for (int i = 0; i < n; i++) {
            if (temp[v][i] != 0) {
                next = i;
                break;
            }
        }
        if (next != -1) {
            temp[v][next] = 0;
            temp[next][v] = 0;
            stack[++top] = next;
        } else {
            cycle[length++] = v;
            top--;
        }
    }
    for (int i = 0; i < length / 2; i++) {
        int value = cycle[i];
        cycle[i] = cycle[length - 1 - i];
        cycle[length - 1 - i] = value;
    }
}

bool checkDirac(int n, const int degree[]) {
    if (n < 3) {
        return false;
    }
    for (int i = 0; i < n; i++) {
        if (2 * degree[i] < n) {
            return false;
        }
    }
    return true;
}

bool findHamiltonCycle(int n, const int graph[][MAX_V], int cycle[]) {
    if (n < 3 || !isConnected(n, graph)) {
        return false;
    }
    bool used[MAX_V] = {};
    int nextVertex[MAX_V] = {};
    int pos = 1;
    cycle[0] = 0;
    used[0] = true;

    while (pos > 0) {
        if (pos == n) {
            if (graph[cycle[n - 1]][cycle[0]] != 0) {
                cycle[n] = cycle[0];
                return true;
            }
            pos--;
            used[cycle[pos]] = false;
            continue;
        }

        bool found = false;
        while (nextVertex[pos] < n && !found) {
            int v = nextVertex[pos]++;
            if (!used[v] && graph[cycle[pos - 1]][v] != 0) {
                cycle[pos] = v;
                used[v] = true;
                pos++;
                if (pos < n) {
                    nextVertex[pos] = 0;
                }
                found = true;
            }
        }
        if (!found) {
            nextVertex[pos] = 0;
            pos--;
            if (pos > 0) {
                used[cycle[pos]] = false;
            }
        }
    }
    return false;
}

void printCycle(ofstream& output, const int cycle[],
                int length, bool letters) {
    for (int i = 0; i < length; i++) {
        if (i > 0) {
            output << " -> ";
        }
        if (letters) {
            output << char('a' + cycle[i]);
        } else {
            output << cycle[i] + 1;
        }
    }
    output << "\n";
}
