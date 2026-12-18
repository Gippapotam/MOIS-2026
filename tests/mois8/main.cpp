#include <cstdio>
#include <cctype>
#include <ctime>
using namespace std;

const int MAX = 100;
const long long LIMIT = 150000000; // 0 снимает ограничение

int readSize(FILE *in);
bool possible(int sum, int left, int target,
              const bool used[], int last);
bool fits(const int a[][MAX], int n, int i, int j,
          int target, const bool used[]);
int search(int a[][MAX], int n, long long &tries);
bool check(const int a[][MAX], int n);
void printSquare(FILE *out, const int a[][MAX], int n);

int main() {
    FILE *out = fopen("output.txt", "w");
    if (!out) return 1;
    FILE *in = fopen("input.txt", "r");
    int n = 0;
    if (in) {
        n = readSize(in);
        fclose(in);
    }
    if (n < 1 || n > MAX) {
        fprintf(out, "Введите одно целое число от 1 до %d.\n",
                MAX);
        fclose(out);
        return 1;
    }

    int a[MAX][MAX] = {};
    long long tries = 0;
    timespec start, finish;
    clock_gettime(CLOCK_MONOTONIC, &start);
    int result = search(a, n, tries);
    clock_gettime(CLOCK_MONOTONIC, &finish);
    long long ns = (finish.tv_sec - start.tv_sec)
                   * 1000000000LL + finish.tv_nsec
                   - start.tv_nsec;

    if (result == 1 && check(a, n)) {
        printSquare(out, a, n);
    } else if (result == 0) {
        fprintf(out, "Все варианты исчерпаны. Решения нет.\n");
    } else if (result == -1) {
        fprintf(out, "Достигнут лимит попыток.\n");
        fprintf(out, "Поиск не завершён.\n");
    } else {
        fprintf(out, "Ошибка проверки квадрата.\n");
        fclose(out);
        return 2;
    }
    fprintf(out, "Попыток = %lld\n", tries);
    fprintf(out, "Время поиска, нс = %lld\n", ns);
    return fclose(out) != 0;
}

int readSize(FILE *in) {
    int c = fgetc(in);
    while (isspace(c)) c = fgetc(in);
    if (c == '+') c = fgetc(in);
    int n = 0;
    while (isdigit(c)) {
        n = n * 10 + c - '0';
        if (n > MAX) return 0;
        c = fgetc(in);
    }
    while (isspace(c)) c = fgetc(in);
    if (c != EOF || ferror(in)) return 0;
    return n;
}

// Можно ли ещё набрать нужную сумму в линии?
bool possible(int sum, int left, int target,
              const bool used[], int last) {
    int need = target - sum;
    if (left == 0) return need == 0;
    if (left == 1)
        return need >= 1 && need <= last && !used[need];

    int low = 0, high = 0;
    int x = 1, y = last;
    for (int k = 0; k < left; k++) {
        while (used[x]) x++;
        while (used[y]) y--;
        low += x;
        high += y;
        x++;
        y--;
    }
    return low <= need && need <= high;
}

// Считаем суммы только для текущего шага.
bool fits(const int a[][MAX], int n, int i, int j,
          int target, const bool used[]) {
    int row = 0, col = 0, d1 = 0, d2 = 0;
    for (int k = 0; k < n; k++) {
        row += a[i][k];
        col += a[k][j];
        d1 += a[k][k];
        d2 += a[k][n - 1 - k];
    }
    int last = n * n;
    int right = n - 1 - j;
    int below = n - 1 - i;
    if (!possible(row, right, target, used, last))
        return false;
    if (!possible(col, below, target, used, last))
        return false;
    if (i == j && !possible(d1, below, target, used, last))
        return false;
    if (i + j == n - 1 &&
        !possible(d2, below, target, used, last))
        return false;
    return true;
}

// 1 — найдено, 0 — вариантов нет, -1 — лимит.
int search(int a[][MAX], int n, long long &tries) {
    bool used[MAX * MAX + 1] = {};
    int target = n * (n * n + 1) / 2;
    int pos = 0;
    while (pos >= 0 && pos < n * n) {
        int i = pos / n, j = pos % n;
        int old = a[i][j];
        used[old] = false;
        a[i][j] = 0;

        // После возврата продолжаем со следующего числа.
        for (int x = old + 1; x <= n * n; x++) {
            if (used[x]) continue;
            if (LIMIT > 0 && tries >= LIMIT) return -1;
            tries++;
            a[i][j] = x;
            used[x] = true;
            if (fits(a, n, i, j, target, used)) break;
            a[i][j] = 0;
            used[x] = false;
        }

        if (a[i][j] != 0)
            pos++;
        else
            pos--;
    }
    if (pos == n * n) return 1;
    return 0;
}

bool check(const int a[][MAX], int n) {
    bool seen[MAX * MAX + 1] = {};
    int target = n * (n * n + 1) / 2;
    int d1 = 0, d2 = 0;
    for (int i = 0; i < n; i++) {
        int row = 0, col = 0;
        for (int j = 0; j < n; j++) {
            int x = a[i][j];
            if (x < 1 || x > n * n || seen[x])
                return false;
            seen[x] = true;
            row += x;
            col += a[j][i];
        }
        if (row != target || col != target) return false;
        d1 += a[i][i];
        d2 += a[i][n - 1 - i];
    }
    return d1 == target && d2 == target;
}

void printSquare(FILE *out, const int a[][MAX], int n) {
    fprintf(out, "Магический квадрат %d x %d\n", n, n);
    fprintf(out, "Магическая сумма = %d\n",
            n * (n * n + 1) / 2);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            fprintf(out, "%6d", a[i][j]);
        fprintf(out, "\n");
    }
    fprintf(out, "Проверка пройдена.\n");
}
