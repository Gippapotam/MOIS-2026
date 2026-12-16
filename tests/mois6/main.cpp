#include <cstdio>
#include <cstring>

constexpr int LIMIT = 100;
constexpr int NAME_SIZE = 16;
#ifndef PROJECT_DIR
#define PROJECT_DIR "."
#endif

// Вершина 1 — корень a. Индекс 0 означает отсутствие потомка.
struct Node {
    char name[NAME_SIZE];
    int child[2];
};

struct Tree {
    Node node[LIMIT + 1];
};

// Код формы 0 зарезервирован для пустой ветви.
struct ShapeTable {
    int small[2 * LIMIT + 1];
    int large[2 * LIMIT + 1];
    int count;
};

struct Info {
    int height;
    int shape;
    bool balanced;
};

int findNode(const Tree &tree, const char name[]);
int addNode(Tree &tree, const char name[]);
bool readTree(FILE *input, Tree &tree);
int postorder(const Tree &tree, int order[]);
int shapeCode(ShapeTable &table, int first, int second);
Info analyze(const Tree &tree, ShapeTable &table);
void printTree(FILE *out, const Tree &tree);
void printInfo(FILE *out, Info info);
void chooseName(const Tree &tree, const char preferred[], char name[]);
void transform(Tree &first, const Tree &second, FILE *out);

int main(int argc, char *argv[]) {
    const char *inputPath = argc > 1 ? argv[1] : PROJECT_DIR "/input.txt";
    const char *outputPath = argc > 2 ? argv[2] : PROJECT_DIR "/output.txt";
    FILE *output = std::fopen(outputPath, "w");
    if (!output) return 1;

    Tree first{}, second{};
    FILE *input = std::fopen(inputPath, "r");
    if (!input) {
        std::fprintf(output, "Ошибка открытия входного файла.\n");
        std::fclose(output);
        return 1;
    }
    char extra;
    bool valid = readTree(input, first) && readTree(input, second)
                 && std::fscanf(input, " %c", &extra) == EOF;
    std::fclose(input);
    if (!valid) {
        std::fprintf(output, "Ошибка входных данных. Проверьте количество и список рёбер каждого дерева.\n");
        std::fclose(output);
        return 1;
    }

    ShapeTable table{};
    Info before = analyze(first, table);
    Info target = analyze(second, table);
    std::fprintf(output, "Дерево 1\n");
    printTree(output, first);
    printInfo(output, before);
    std::fprintf(output, "\nДерево 2\n");
    printTree(output, second);
    printInfo(output, target);

    bool same = before.shape == target.shape;
    std::fprintf(output, "\nИзоморфны до изменений: %s\n", same ? "да" : "нет");
    std::fprintf(output, "\nОперации над деревом 1\n");
    if (same) std::fprintf(output, "Изменения не требуются.\n");
    else transform(first, second, output);

    ShapeTable check{};
    Info after = analyze(first, check);
    target = analyze(second, check);
    std::fprintf(output, "\nДерево 1 после проверки и преобразования\n");
    printTree(output, first);
    printInfo(output, after);
    std::fprintf(output, "Изоморфны после проверки: %s\n",
                 after.shape == target.shape ? "да" : "нет");
    return std::fclose(output) == 0 && after.shape == target.shape ? 0 : 1;
}

int findNode(const Tree &tree, const char name[]) {
    for (int i = 1; i <= LIMIT; ++i)
        if (std::strcmp(tree.node[i].name, name) == 0) return i;
    return 0;
}

int addNode(Tree &tree, const char name[]) {
    for (int i = 1; i <= LIMIT; ++i) {
        if (tree.node[i].name[0] == '\0') {
            std::strcpy(tree.node[i].name, name);
            return i;
        }
    }
    return 0;
}

bool readTree(FILE *input, Tree &tree) {
    int edges;
    if (std::fscanf(input, "%d", &edges) != 1 || edges < 0 || edges >= LIMIT)
        return false;
    addNode(tree, "a");
    int parent[LIMIT + 1]{};
    char p[NAME_SIZE + 1], c[NAME_SIZE + 1];
    for (int i = 0; i < edges; ++i) {
        if (std::fscanf(input, "%16s %16s", p, c) != 2
            || std::strlen(p) >= NAME_SIZE || std::strlen(c) >= NAME_SIZE) return false;
        int u = findNode(tree, p);
        if (!u) u = addNode(tree, p);
        int v = findNode(tree, c);
        if (!v) v = addNode(tree, c);
        if (!u || !v || v == 1 || parent[v] || tree.node[u].child[1]) return false;
        int side = tree.node[u].child[0] ? 1 : 0;
        tree.node[u].child[side] = v;
        parent[v] = u;
    }
    // У каждой некорневой вершины не более одного родителя.
    // Если часть рёбер недостижима из a, вход не задаёт одно дерево.
    int order[LIMIT];
    return postorder(tree, order) == edges + 1;
}

int postorder(const Tree &tree, int order[]) {
    int stack[LIMIT], top = 0, count = 0;
    stack[top++] = 1;
    while (top > 0) {
        int u = stack[--top];
        order[count++] = u;
        for (int side = 0; side < 2; ++side) {
            int v = tree.node[u].child[side];
            if (v) stack[top++] = v;
        }
    }
    // Корень, право, лево -> лево, право, корень.
    for (int i = 0; i < count / 2; ++i) {
        int tmp = order[i];
        order[i] = order[count - 1 - i];
        order[count - 1 - i] = tmp;
    }
    return count;
}

int shapeCode(ShapeTable &table, int first, int second) {
    int small = first < second ? first : second;
    int large = first < second ? second : first;
    for (int i = 1; i <= table.count; ++i)
        if (table.small[i] == small && table.large[i] == large) return i;
    ++table.count;
    table.small[table.count] = small;
    table.large[table.count] = large;
    return table.count;
}

Info analyze(const Tree &tree, ShapeTable &table) {
    int order[LIMIT];
    int count = postorder(tree, order);
    Info info[LIMIT + 1]{};
    info[0] = {-1, 0, true};
    for (int i = 0; i < count; ++i) {
        int u = order[i];
        Info left = info[tree.node[u].child[0]];
        Info right = info[tree.node[u].child[1]];
        int diff = left.height - right.height;
        int taller = left.height > right.height ? left.height : right.height;
        info[u].height = taller + 1;
        info[u].balanced = left.balanced && right.balanced && diff >= -1 && diff <= 1;
        info[u].shape = shapeCode(table, left.shape, right.shape);
    }
    return info[1];
}

void printTree(FILE *out, const Tree &tree) {
    int stack[LIMIT], top = 0;
    int depth[LIMIT + 1]{}, position[LIMIT + 1]{};
    stack[top++] = 1;
    while (top > 0) {
        int u = stack[--top];
        const char *label = position[u] == 0 ? "Л" : "П";
        if (u == 1) std::fprintf(out, "%s\n", tree.node[u].name);
        else std::fprintf(out, "%*s%s: %s\n", 2 * depth[u], "", label, tree.node[u].name);
        for (int side = 1; side >= 0; --side) {
            int v = tree.node[u].child[side];
            if (v) {
                depth[v] = depth[u] + 1;
                position[v] = side;
                stack[top++] = v;
            }
        }
    }
}

void printInfo(FILE *out, Info info) {
    std::fprintf(out, "Высота (в рёбрах): %d\nСбалансировано: %s\n",
                 info.height, info.balanced ? "да" : "нет");
}

void chooseName(const Tree &tree, const char preferred[], char name[]) {
    std::strcpy(name, preferred);
    for (int number = 1; findNode(tree, name); ++number)
        std::snprintf(name, NAME_SIZE, "v%d", number);
}

void transform(Tree &first, const Tree &second, FILE *out) {
    int order1[LIMIT], order2[LIMIT];
    int n1 = postorder(first, order1);
    int n2 = postorder(second, order2);
    int partner[LIMIT + 1]{};  // Индекс в дереве 2 -> индекс в дереве 1.
    bool keep[LIMIT + 1]{};
    partner[1] = 1;
    keep[1] = true;

    // Совмещаем корни. Сохраняем вершины на общих путях из корня.
    for (int i = n2 - 1; i >= 0; --i) {
        int v = order2[i];
        int u = partner[v];
        if (!u) continue;
        for (int side = 0; side < 2; ++side) {
            int t = second.node[v].child[side];
            int s = first.node[u].child[side];
            if (t && s) {
                partner[t] = s;
                keep[s] = true;
            }
        }
    }

    // Сначала обрабатываем потомков, поэтому удаляем только листья.
    for (int i = 0; i < n1; ++i) {
        int u = order1[i];
        for (int side = 0; side < 2; ++side) {
            int v = first.node[u].child[side];
            if (v && !keep[v]) {
                std::fprintf(out, "Удалить %s у %s.\n", first.node[v].name, first.node[u].name);
                first.node[u].child[side] = 0;
                first.node[v] = {};
            }
        }
    }

    // Идём от корня второго дерева и добавляем недостающих потомков.
    for (int i = n2 - 1; i >= 0; --i) {
        int v = order2[i];
        int u = partner[v];
        for (int side = 0; side < 2; ++side) {
            int t = second.node[v].child[side];
            if (t && !partner[t]) {
                char name[NAME_SIZE];
                chooseName(first, second.node[t].name, name);
                partner[t] = addNode(first, name);
                first.node[u].child[side] = partner[t];
                std::fprintf(out, "Добавить %s к %s (%s).\n", name, first.node[u].name,
                             side == 0 ? "слева" : "справа");
            }
        }
    }
}
