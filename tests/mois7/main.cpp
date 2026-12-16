#include <cstdio>

#ifndef LAB_DIR
#define LAB_DIR "."
#endif

const int MAX_N = 100;

// Прототипы
bool validPermutation(const int p[], int n);
int splitCycles(const int p[], int n, int path[], int end[]);
long long gcd(long long a, long long b);
long long permutationOrder(const int end[], int count);
int countInversions(const int p[], int n);
const char* parity(int number);
void writePermutation(FILE* out, const int p[], int n);

int addMod(int a, int b, int m);
int inverse(int a, int m);
int elementOrder(int a, int m);
int cosetElement(int representative, int position, int step);
void writeSet(FILE* out, const int values[], int size);
void writeCoset(FILE* out, int representative, int size, int step);
void writeCayley(FILE* out, int size, int step, int modulus);
void writeGroup(FILE* out, int m, int chosenSize);

bool contains(const int values[], int size, int x);
bool buildMap(int domain, int modulus, int base, const int target[],
              int targetSize, int values[]);
void kernelAndImage(const int values[], int domain, int kernel[], int& nk,
                    int image[], int& ni);
bool writeMap(FILE* out, int domain, int modulus, int base,
              const int target[], int targetSize);

bool sameArray(const int a[], const int b[], int size);
bool checkPermutation(FILE* log, const int p[], int n, int cycles,
                      int inv, long long order, const int expectedEnd[],
                      const int expectedPath[]);
bool checkMap(FILE* log, int domain, int modulus, int base, const int target[],
              const int expectedValues[], const int expectedKernel[], int nk);
int runTests(FILE* log);

int main() {
    FILE* tests = std::fopen(LAB_DIR "/tests.txt", "w");
    if (!tests) return 1;
    int passed = runTests(tests);
    if (std::fclose(tests) != 0 || passed != 10) return 1;

    FILE* out = std::fopen(LAB_DIR "/output.txt", "w");
    if (!out) return 1;
    FILE* in = std::fopen(LAB_DIR "/input.txt", "r");
    if (!in) {
        std::fprintf(out, "Ошибка: не удалось открыть input.txt.\n");
        std::fclose(out);
        return 1;
    }

    int n, p[MAX_N + 1] = {}, m, chosenSize, base1, base2;
    bool ok = std::fscanf(in, "%d", &n) == 1 && n >= 1 && n <= MAX_N;
    for (int i = 1; ok && i <= n; ++i)
        ok = std::fscanf(in, "%d", &p[i]) == 1;
    ok = ok && validPermutation(p, n);
    ok = ok && std::fscanf(in, "%d%d%d%d", &m, &chosenSize, &base1, &base2) == 4;
    ok = ok && m >= 1 && m <= MAX_N && chosenSize >= 1 && m % chosenSize == 0;
    std::fclose(in);

    if (ok) {
        writePermutation(out, p, n);
        writeGroup(out, m, chosenSize);
        std::fprintf(out, "\n3. Гомоморфизмы\n");
        const int b1[] = {1, 2, 3, 4};
        const int b2[] = {1, 3, 9, 27};
        bool first = writeMap(out, 8, 5, base1, b1, 4);
        bool second = writeMap(out, 4, 80, base2, b2, 4);
        ok = first && second;
    } else {
        std::fprintf(out, "Ошибка в input.txt. Проверьте подстановку, модуль, "
                          "порядок подгруппы и наличие двух образов единицы.\n");
    }
    if (std::fclose(out) != 0) return 1;
    return ok ? 0 : 1;
}

// Реализация функций. В подстановке p[i] — образ числа i.
bool validPermutation(const int p[], int n) {
    if (n < 1 || n > MAX_N) return false;
    bool used[MAX_N + 1] = {};
    for (int i = 1; i <= n; ++i) {
        if (p[i] < 1 || p[i] > n || used[p[i]]) return false;
        used[p[i]] = true;
    }
    return true;
}

int splitCycles(const int p[], int n, int path[], int end[]) {
    bool used[MAX_N + 1] = {};
    int count = 0, length = 0;
    end[0] = 0;
    for (int i = 1; i <= n; ++i) {
        if (used[i]) continue;
        int x = i;
        while (!used[x]) {
            used[x] = true;
            path[length++] = x;
            x = p[x];
        }
        end[++count] = length;  // Цикл занимает позиции от end[c-1] до end[c]-1.
    }
    return count;
}

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

long long permutationOrder(const int end[], int count) {
    long long order = 1;
    for (int c = 1; c <= count; ++c) {
        int length = end[c] - end[c - 1];
        order = order / gcd(order, length) * length;
    }
    return order;
}

int countInversions(const int p[], int n) {
    int total = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
            if (p[i] > p[j]) ++total;
    return total;
}

const char* parity(int number) {
    return number % 2 == 0 ? "чётная" : "нечётная";
}

void writePermutation(FILE* out, const int p[], int n) {
    int path[MAX_N], end[MAX_N + 1];
    int count = splitCycles(p, n, path, end);
    int inv = countInversions(p, n);
    std::fprintf(out, "1. Подстановка\nСтрока: ");
    for (int i = 1; i <= n; ++i) std::fprintf(out, "%d ", p[i]);
    std::fprintf(out, "\nЦиклы: ");
    for (int c = 1; c <= count; ++c) {
        std::fprintf(out, "(");
        for (int i = end[c - 1]; i < end[c]; ++i)
            std::fprintf(out, "%s%d", i == end[c - 1] ? "" : " ", path[i]);
        std::fprintf(out, ")");
    }
    std::fprintf(out, "\nСтепень: %d\nПорядок: %lld\n", n, permutationOrder(end, count));
    std::fprintf(out, "Транспозиций: %d — %s\n", n - count, parity(n - count));
    std::fprintf(out, "Инверсий: %d — %s\n", inv, parity(inv));
}

int addMod(int a, int b, int m) {
    return (a + b) % m;
}

int inverse(int a, int m) {
    return (m - a) % m;
}

int elementOrder(int a, int m) {
    return static_cast<int>(m / gcd(a, m));
}

int cosetElement(int representative, int position, int step) {
    return representative + position * step;
}

void writeSet(FILE* out, const int values[], int size) {
    std::fprintf(out, "{");
    for (int i = 0; i < size; ++i)
        std::fprintf(out, "%s%d", i == 0 ? "" : ", ", values[i]);
    std::fprintf(out, "}");
}

void writeCoset(FILE* out, int representative, int size, int step) {
    int values[MAX_N];
    for (int i = 0; i < size; ++i)
        values[i] = cosetElement(representative, i, step);
    writeSet(out, values, size);
}

// step=1 для всей группы и для номеров классов. Для подгруппы step=m/|H|.
void writeCayley(FILE* out, int size, int step, int modulus) {
    std::fprintf(out, "%4s |", "+");
    for (int j = 0; j < size; ++j) std::fprintf(out, "%4d", j * step);
    std::fprintf(out, "\n");
    for (int i = 0; i < size; ++i) {
        std::fprintf(out, "%4d |", i * step);
        for (int j = 0; j < size; ++j)
            std::fprintf(out, "%4d", addMod(i * step, j * step, modulus));
        std::fprintf(out, "\n");
    }
}

void writeGroup(FILE* out, int m, int chosenSize) {
    std::fprintf(out, "\n2. Группа Z_%d, сложение по модулю %d\n", m, m);
    writeCayley(out, m, 1, m);
    std::fprintf(out, "Нейтральный элемент: 0\nЭлемент | Обратный | Порядок\n");
    for (int a = 0; a < m; ++a)
        std::fprintf(out, "%7d | %8d | %7d\n", a, inverse(a, m), elementOrder(a, m));
    std::fprintf(out, "Группа циклическая. Подгруппы и их фактор-множества:\n");

    for (int size = 1; size <= m; ++size) {
        if (m % size != 0) continue;
        int step = m / size;
        std::fprintf(out, "H_%d = ", size);
        writeCoset(out, 0, size, step);
        std::fprintf(out, ", порядок %d, порождающие: ", size);
        for (int a = 0; a < m; ++a)
            if (elementOrder(a, m) == size) std::fprintf(out, "%d ", a);
        std::fprintf(out, "\nG/H_%d = {", size);
        for (int r = 0; r < step; ++r) {
            if (r > 0) std::fprintf(out, ", ");
            writeCoset(out, r, size, step);
        }
        std::fprintf(out, "}\n");
    }

    int step = m / chosenSize;
    std::fprintf(out, "Таблица Кэли H_%d\n", chosenSize);
    writeCayley(out, chosenSize, step, m);
    std::fprintf(out, "Таблица Кэли G/H_%d (номер r обозначает класс r+H_%d)\n",
                 chosenSize, chosenSize);
    writeCayley(out, step, 1, step);
}

bool contains(const int values[], int size, int x) {
    for (int i = 0; i < size; ++i)
        if (values[i] == x) return true;
    return false;
}

// f(0)=1. Каждое следующее значение получаем умножением на f(1).
bool buildMap(int domain, int modulus, int base, const int target[],
              int targetSize, int values[]) {
    if (!contains(target, targetSize, base)) return false;
    values[0] = 1;
    for (int x = 1; x < domain; ++x) {
        values[x] = values[x - 1] * base % modulus;
        if (!contains(target, targetSize, values[x])) return false;
    }
    for (int x = 0; x < domain; ++x)
        for (int y = 0; y < domain; ++y)
            if (values[addMod(x, y, domain)] != values[x] * values[y] % modulus)
                return false;
    return true;
}

void kernelAndImage(const int values[], int domain, int kernel[], int& nk,
                    int image[], int& ni) {
    nk = 0;
    ni = 0;
    for (int x = 0; x < domain; ++x) {
        if (values[x] == 1) kernel[nk++] = x;
        if (!contains(image, ni, values[x])) image[ni++] = values[x];
    }
}

bool writeMap(FILE* out, int domain, int modulus, int base,
              const int target[], int targetSize) {
    int values[MAX_N], kernel[MAX_N], image[MAX_N], nk, ni;
    std::fprintf(out, "\nf(x) = %d^x mod %d, область Z_%d, целевая группа ",
                 base, modulus, domain);
    writeSet(out, target, targetSize);
    if (!buildMap(domain, modulus, base, target, targetSize, values)) {
        std::fprintf(out, "\nВыбранное f(1) не задаёт такой гомоморфизм.\n");
        return false;
    }
    std::fprintf(out, "\nx    ");
    for (int x = 0; x < domain; ++x) std::fprintf(out, "%4d", x);
    std::fprintf(out, "\nf(x) ");
    for (int x = 0; x < domain; ++x) std::fprintf(out, "%4d", values[x]);

    kernelAndImage(values, domain, kernel, nk, image, ni);
    std::fprintf(out, "\nЯдро: ");
    writeSet(out, kernel, nk);
    std::fprintf(out, "\nОбраз: ");
    writeSet(out, image, ni);
    std::fprintf(out, "\nСохранение операции: %d из %d пар\n", domain * domain, domain * domain);
    std::fprintf(out, "Инъективность: %s\nСюръективность: %s\nИзоморфизм: %s\n",
                 nk == 1 ? "да" : "нет", ni == targetSize ? "да" : "нет",
                 nk == 1 && ni == targetSize ? "да" : "нет");
    return true;
}

bool sameArray(const int a[], const int b[], int size) {
    for (int i = 0; i < size; ++i)
        if (a[i] != b[i]) return false;
    return true;
}

bool checkPermutation(FILE* log, const int p[], int n, int cycles,
                      int inv, long long order, const int expectedEnd[],
                      const int expectedPath[]) {
    if (!validPermutation(p, n)) return false;
    int path[MAX_N], end[MAX_N + 1];
    int count = splitCycles(p, n, path, end);
    int actualInv = countInversions(p, n);
    long long actualOrder = permutationOrder(end, count);
    std::fprintf(log, "  Циклов / инверсий / порядок: ожидалось %d / %d / %lld, "
                      "получено %d / %d / %lld.\n", cycles, inv, order,
                 count, actualInv, actualOrder);
    return count == cycles && actualInv == inv && actualOrder == order
        && (n - count) % 2 == actualInv % 2
        && sameArray(end, expectedEnd, count + 1) && sameArray(path, expectedPath, n);
}

bool checkMap(FILE* log, int domain, int modulus, int base, const int target[],
              const int expectedValues[], const int expectedKernel[], int nk) {
    int values[MAX_N], kernel[MAX_N], image[MAX_N], actualNk, ni;
    if (!buildMap(domain, modulus, base, target, 4, values)) return false;
    kernelAndImage(values, domain, kernel, actualNk, image, ni);
    std::fprintf(log, "  Ожидаемое ядро ");
    writeSet(log, expectedKernel, nk);
    std::fprintf(log, ", полученное ");
    writeSet(log, kernel, actualNk);
    std::fprintf(log, ". Размер образа: ожидалось 4, получено %d.\n", ni);
    return sameArray(values, expectedValues, domain) && actualNk == nk
        && sameArray(kernel, expectedKernel, nk) && ni == 4;
}

int runTests(FILE* log) {
    bool ok[10] = {};
    const char* names[] = {
        "Критический: один элемент", "Маленький: обмен двух элементов",
        "Средний: циклы длин 2 и 3", "Средний: подстановка варианта 6",
        "Большой: 100 элементов в обратном порядке", "Критический: ошибочные подстановки",
        "Маленький: таблица, обратные и порядки Z_6",
        "Средний: все подгруппы Z_6, классы и фактор-группа",
        "Средний: отображение из Z_8", "Маленький: отображение из Z_4"
    };
    // Входные строки нумеруются с 1. Первый ноль — не элемент подстановки.
    const int p1[] = {0, 1}, e1[] = {0, 1}, a1[] = {1};
    const int p2[] = {0, 2, 1}, e2[] = {0, 2}, a2[] = {1, 2};
    const int p3[] = {0, 2, 1, 4, 5, 3}, e3[] = {0, 2, 5}, a3[] = {1, 2, 3, 4, 5};
    const int p4[] = {0, 6, 3, 2, 5, 1, 4}, e4[] = {0, 4, 6}, a4[] = {1, 6, 4, 5, 2, 3};
    std::fprintf(log, "Подробности проверок подстановок 1–5 по порядку\n");
    ok[0] = checkPermutation(log, p1, 1, 1, 0, 1, e1, a1);
    ok[1] = checkPermutation(log, p2, 2, 1, 1, 2, e2, a2);
    ok[2] = checkPermutation(log, p3, 5, 2, 3, 6, e3, a3);
    ok[3] = checkPermutation(log, p4, 6, 2, 10, 4, e4, a4);

    int reverse[MAX_N + 1] = {}, end[MAX_N + 1] = {}, path[MAX_N];
    for (int i = 1; i <= MAX_N; ++i) reverse[i] = MAX_N + 1 - i;
    for (int i = 0; i < MAX_N / 2; ++i) {
        path[2 * i] = i + 1;
        path[2 * i + 1] = MAX_N - i;
        end[i + 1] = 2 * (i + 1);
    }
    ok[4] = checkPermutation(log, reverse, 100, 50, 4950, 2, end, path);
    const int repeated[] = {0, 2, 2}, zero[] = {0, 0, 1}, tooLarge[] = {0, 1, 3};
    ok[5] = !validPermutation(repeated, 2) && !validPermutation(zero, 2)
         && !validPermutation(tooLarge, 2) && !validPermutation(p1, 0)
         && !validPermutation(p1, MAX_N + 1);

    const int inverses[] = {0, 5, 4, 3, 2, 1}, orders[] = {1, 6, 3, 2, 3, 6};
    const int row[] = {0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4};
    ok[6] = true;
    for (int a = 0; a < 6; ++a) {
        if (inverse(a, 6) != inverses[a] || elementOrder(a, 6) != orders[a]) ok[6] = false;
        for (int b = 0; b < 6; ++b)
            if (addMod(a, b, 6) != row[a + b]) ok[6] = false;
    }

    // Подгруппы порядков 1, 2, 3 и 6. Эталонные классы выписаны по строкам.
    const int sizes[] = {1, 2, 3, 6};
    const int classes[][6] = {{0, 1, 2, 3, 4, 5}, {0, 3, 1, 4, 2, 5},
                              {0, 2, 4, 1, 3, 5}, {0, 1, 2, 3, 4, 5}};
    const int quotient[][3] = {{0, 1, 2}, {1, 2, 0}, {2, 0, 1}};
    ok[7] = true;
    for (int k = 0; k < 4; ++k) {
        int size = sizes[k], step = 6 / size;
        for (int r = 0; r < step; ++r)
            for (int i = 0; i < size; ++i)
                if (cosetElement(r, i, step) != classes[k][r * size + i]) ok[7] = false;
    }
    for (int r = 0; r < 3; ++r)
        for (int s = 0; s < 3; ++s)
            if (addMod(r, s, 3) != quotient[r][s]) ok[7] = false;

    std::fprintf(log, "Подробности проверок гомоморфизмов 9 и 10\n");
    const int b1[] = {1, 2, 3, 4}, v1[] = {1, 2, 4, 3, 1, 2, 4, 3}, k1[] = {0, 4};
    const int b2[] = {1, 3, 9, 27}, v2[] = {1, 3, 9, 27}, k2[] = {0};
    ok[8] = checkMap(log, 8, 5, 2, b1, v1, k1, 2);
    ok[9] = checkMap(log, 4, 80, 3, b2, v2, k2, 1);

    int passed = 0;
    std::fprintf(log, "\nРезультаты\n");
    for (int i = 0; i < 10; ++i) {
        std::fprintf(log, "%2d. %s — %s\n", i + 1, names[i], ok[i] ? "ПРОЙДЕН" : "ОШИБКА");
        if (ok[i]) ++passed;
    }
    std::fprintf(log, "Пройдено %d из 10.\n", passed);
    return passed;
}
