#include <cstdio>
#include <cctype>
using namespace std;

const int MAX = 100;

int readSize(FILE *in);
bool search(int a[][MAX], int n, int sum);
void oddSquare(int a[][MAX], int n);
void evenFour(int a[][MAX], int n);
void exchange(int &x, int &y);
void evenTwo(int a[][MAX], int n);
bool check(const int a[][MAX], int n, int sum);
void writeSquare(FILE *out, const int a[][MAX],
                 int n, int sum);

int main() {
    FILE *out = fopen("output.txt", "w");
    if (!out) return 1;

    FILE *in = fopen("input.txt", "r");
    if (!in) {
        fprintf(out, "Не удалось открыть input.txt.\n");
        fclose(out);
        return 1;
    }
    int n = readSize(in);
    fclose(in);
    if (n < 1 || n > MAX) {
        fprintf(out, "Введите целое число от 1 до %d.\n", MAX);
        fclose(out);
        return 1;
    }

    int a[MAX][MAX] = {};
    int sum = n * (n * n + 1) / 2;
    bool found = true;
    if (n <= 4)
        found = search(a, n, sum);
    else if (n % 2 == 1)
        oddSquare(a, n);
    else if (n % 4 == 0)
        evenFour(a, n);
    else
        evenTwo(a, n);

    if (!found) {
        fprintf(out, "Для n = %d решения нет.\n", n);
    } else if (check(a, n, sum)) {
        writeSquare(out, a, n, sum);
    } else {
        fprintf(out, "Ошибка построения квадрата.\n");
        fclose(out);
        return 1;
    }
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

// Перебор с возвратом для n от 1 до 4.
bool search(int a[][MAX], int n, int sum) {
    bool used[17] = {};
    int pos = 0;
    while (pos >= 0 && pos < n * n) {
        int i = pos / n, j = pos % n;
        int x = a[i][j];
        used[x] = false;
        a[i][j] = 0;

        int row = 0, col = 0, d1 = 0, d2 = 0;
        for (int k = 0; k < n; k++) {
            row += a[i][k];
            col += a[k][j];
            d1 += a[k][k];
            d2 += a[k][n - 1 - k];
        }

        // При возврате пробуем следующее число.
        for (x++; x <= n * n; x++) {
            if (used[x]) continue;
            if (row + x > sum || col + x > sum) continue;
            if (j == n - 1 && row + x != sum) continue;
            if (i == n - 1 && col + x != sum) continue;
            if (i == n - 1 && j == n - 1 && d1 + x != sum)
                continue;
            if (i == n - 1 && j == 0 && d2 + x != sum)
                continue;
            break;
        }
        if (x <= n * n) {
            a[i][j] = x;
            used[x] = true;
            pos++;
        } else {
            pos--;
        }
    }
    return pos == n * n;
}

// Нечётный порядок.
void oddSquare(int a[][MAX], int n) {
    int i = 0, j = n / 2;
    for (int x = 1; x <= n * n; x++) {
        a[i][j] = x;
        int row = (i + n - 1) % n;
        int col = (j + 1) % n;
        if (a[row][col] == 0) {
            i = row;
            j = col;
        } else {
            i = (i + 1) % n;
        }
    }
}

// Порядок кратен четырём.
void evenFour(int a[][MAX], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int x = i * n + j + 1;
            int r = i % 4, c = j % 4;
            if (r == c || r + c == 3)
                a[i][j] = n * n + 1 - x;
            else
                a[i][j] = x;
        }
    }
}

void exchange(int &x, int &y) {
    int temp = x;
    x = y;
    y = temp;
}

// При делении порядка на 4 остаток равен 2.
void evenTwo(int a[][MAX], int n) {
    int m = n / 2, k = m / 2;
    oddSquare(a, m);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            int x = a[i][j];
            a[i][j + m] = x + 2 * m * m;
            a[i + m][j] = x + 3 * m * m;
            a[i + m][j + m] = x + m * m;
        }
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < k; j++)
            exchange(a[i][j], a[i + m][j]);
        for (int j = n - k + 1; j < n; j++)
            exchange(a[i][j], a[i + m][j]);
    }
    // Две поправки в средних строках левых блоков.
    exchange(a[k][0], a[k + m][0]);
    exchange(a[k][k], a[k + m][k]);
}

bool check(const int a[][MAX], int n, int sum) {
    bool seen[MAX * MAX + 1] = {};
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
        if (row != sum || col != sum) return false;
        d1 += a[i][i];
        d2 += a[i][n - 1 - i];
    }
    return d1 == sum && d2 == sum;
}

void writeSquare(FILE *out, const int a[][MAX],
                 int n, int sum) {
    fprintf(out, "Магический квадрат %d x %d\n", n, n);
    fprintf(out, "Магическая сумма = %d\n", sum);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            fprintf(out, "%6d", a[i][j]);
        fprintf(out, "\n");
    }
    fprintf(out, "Проверка пройдена.\n");
}
