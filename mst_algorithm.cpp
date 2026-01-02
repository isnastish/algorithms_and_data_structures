//
// Created by Alexey Yevtushenko on 2026-01-02.
//

/*
 * Алгоритми пошуку мінімального остовного дерева: Прима та Крускала
 *
 * Граф за варіантом 5:
 * Вершини: 1-10
 * Завдання: Знайти MST та порівняти алгоритми за часом та кількістю операцій
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <climits>

using namespace std;

// Структура для зберігання ребра графа
struct Edge {
    int u, v, weight;  // вершини u, v та вага ребра
};

// Структура для зберігання статистики виконання
struct Stats {
    int operations;        // кількість операцій
    double time_ms;        // час виконання в мілісекундах
    int mst_weight;        // загальна вага MST
    vector<Edge> mst_edges; // ребра MST
};

// Глобальні змінні графа
vector<Edge> edges;
int V = 10; // Кількість вершин

// Ініціалізація графа за варіантом 5
void initGraph() {
    edges = {
        {1, 2, 2}, {1, 3, 4}, {1, 4, 3},
        {2, 8, 6},
        {3, 4, 6}, {3, 5, 5},
        {4, 8, 7},
        {5, 6, 4}, {5, 9, 2}, {5, 10, 1},
        {6, 9, 3},
        {7, 8, 5}, {7, 9, 4},
        {8, 9, 5},
        {9, 10, 2}
    };
}

// ==================== АЛГОРИТМ ПРИМА ====================
// Принцип: починаємо з однієї вершини та поступово додаємо
// найближчі вершини до вже побудованого дерева

Stats primMST() {
    Stats stats = {0, 0, 0, {}};
    auto start = chrono::high_resolution_clock::now();

    // key[v] - мінімальна вага ребра для досягнення вершини v
    vector<int> key(V + 1, INT_MAX);
    // inMST[v] - чи включена вершина v до MST
    vector<bool> inMST(V + 1, false);
    // parent[v] - батьківська вершина в MST
    vector<int> parent(V + 1, -1);

    key[1] = 0; // Починаємо з вершини 1

    // Повторюємо V разів - додаємо по одній вершині
    for (int count = 0; count < V; count++) {
        // Крок 1: Знаходимо вершину з мінімальним ключем, яка ще не в MST
        int u = -1, minKey = INT_MAX;
        for (int v = 1; v <= V; v++) {
            stats.operations++;
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1) break;
        inMST[u] = true; // Додаємо вершину u до MST

        // Крок 2: Оновлюємо ключі сусідніх вершин
        for (const Edge& e : edges) {
            stats.operations++;
            int v = -1, w = e.weight;

            // Перевіряємо, чи ребро з'єднує u з іншою вершиною
            if (e.u == u) v = e.v;
            else if (e.v == u) v = e.u;

            // Якщо знайдено коротший шлях до v - оновлюємо
            if (v != -1 && !inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
            }
        }
    }

    // Формуємо список ребер MST та обчислюємо загальну вагу
    for (int v = 2; v <= V; v++) {
        if (parent[v] != -1) {
            for (const Edge& e : edges) {
                if ((e.u == v && e.v == parent[v]) || (e.v == v && e.u == parent[v])) {
                    stats.mst_edges.push_back({parent[v], v, e.weight});
                    stats.mst_weight += e.weight;
                    break;
                }
            }
        }
    }

    auto end = chrono::high_resolution_clock::now();
    stats.time_ms = chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000.0;
    return stats;
}

// ==================== АЛГОРИТМ КРУСКАЛА ====================
// Принцип: сортуємо всі ребра за вагою та додаємо їх по черзі,
// якщо вони не утворюють цикл (використовуємо Union-Find)

// Структура даних Union-Find (система неперетинних множин)
vector<int> parent_uf, rank_uf;

// Знаходження кореня множини (з стисненням шляху)
int find(int x, int& ops) {
    ops++;
    if (parent_uf[x] != x)
        parent_uf[x] = find(parent_uf[x], ops); // Стиснення шляху
    return parent_uf[x];
}

// Об'єднання двох множин (з рангом)
void unite(int x, int y, int& ops) {
    ops++;
    int px = find(x, ops), py = find(y, ops);
    // Приєднуємо менше дерево до більшого
    if (rank_uf[px] < rank_uf[py]) swap(px, py);
    parent_uf[py] = px;
    if (rank_uf[px] == rank_uf[py]) rank_uf[px]++;
}

Stats kruskalMST() {
    Stats stats = {0, 0, 0, {}};
    auto start = chrono::high_resolution_clock::now();

    // Ініціалізація Union-Find: кожна вершина - окрема множина
    parent_uf.resize(V + 1);
    rank_uf.resize(V + 1, 0);
    for (int i = 0; i <= V; i++) parent_uf[i] = i;

    // Крок 1: Сортуємо ребра за вагою (від меншої до більшої)
    vector<Edge> sortedEdges = edges;
    sort(sortedEdges.begin(), sortedEdges.end(),
         [&](const Edge& a, const Edge& b) {
             stats.operations++;
             return a.weight < b.weight;
         });

    // Крок 2: Перебираємо ребра та додаємо, якщо не утворюють цикл
    for (const Edge& e : sortedEdges) {
        int pu = find(e.u, stats.operations); // Корінь множини вершини u
        int pv = find(e.v, stats.operations); // Корінь множини вершини v

        // Якщо вершини в різних множинах - ребро не утворює цикл
        if (pu != pv) {
            stats.mst_edges.push_back(e);
            stats.mst_weight += e.weight;
            unite(e.u, e.v, stats.operations); // Об'єднуємо множини

            // MST містить V-1 ребер
            if (stats.mst_edges.size() == V - 1) break;
        }
    }

    auto end = chrono::high_resolution_clock::now();
    stats.time_ms = chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000.0;
    return stats;
}

// Виведення результатів роботи алгоритму
void printMST(const string& name, const Stats& stats) {
    cout << name << ":" << endl;
    cout << "  Ребра MST: ";
    for (const Edge& e : stats.mst_edges) {
        cout << "(" << e.u << "-" << e.v << ":" << e.weight << ") ";
    }
    cout << endl;
    cout << "  Загальна вага: " << stats.mst_weight << endl;
    cout << "  Операцій: " << stats.operations << endl;
    cout << "  Час: " << stats.time_ms << " мс" << endl;
}

static void run_kruskal_and_prim_algorithms() {
    cout << "========================================" << endl;
    cout << "МІНІМАЛЬНЕ ОСТОВНЕ ДЕРЕВО (MST)" << endl;
    cout << "Алгоритми Прима та Крускала (Варіант 5)" << endl;
    cout << "========================================\n" << endl;

    initGraph();

    cout << "Ребра графа:" << endl;
    for (const Edge& e : edges) {
        cout << "  " << e.u << " -- " << e.v << " : " << e.weight << endl;
    }
    cout << "\nВершин: " << V << ", Ребер: " << edges.size() << endl;

    cout << "\n========================================" << endl;

    Stats prim = primMST();
    printMST("АЛГОРИТМ ПРИМА", prim);

    cout << "\n----------------------------------------" << endl;

    Stats kruskal = kruskalMST();
    printMST("АЛГОРИТМ КРУСКАЛА", kruskal);

    cout << "\n========================================" << endl;
    cout << "ПОРІВНЯЛЬНА ТАБЛИЦЯ" << endl;
    cout << "========================================" << endl;
    cout << "Алгоритм     | Вага | Операцій | Час (мс)" << endl;
    cout << "-------------|------|----------|----------" << endl;
    cout << "Прима        | " << prim.mst_weight << "   | " << prim.operations
         << "        | " << prim.time_ms << endl;
    cout << "Крускала     | " << kruskal.mst_weight << "   | " << kruskal.operations
         << "         | " << kruskal.time_ms << endl;

    cout << "\nВисновок:" << endl;
    cout << "- Обидва алгоритми знаходять MST з вагою " << prim.mst_weight << endl;
    cout << "- Прима: O(V^2) або O(E log V) з купою" << endl;
    cout << "- Крускала: O(E log E) через сортування" << endl;
}
