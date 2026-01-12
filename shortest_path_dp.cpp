//
// Created by Alexey Yevtushenko on 2026-01-02.
//
/*
 * Динамічне програмування: пошук мінімального шляху у зваженому графі
 * + Хеш-таблиця з видаленням парних чисел
 * Варіант 5
 */

/*
 * Динамічне програмування: пошук мінімального шляху у зваженому графі
 * Використання std::map для зберігання відстаней
 * Варіант 5
 */

#include <iostream>
#include <vector>
#include <map>
#include <climits>

using namespace std;

const int INF = INT_MAX;
const int V = 16;

struct Edge {
    int to, weight;
};

vector<vector<Edge>> graph(V + 1);
vector<int> parent(V + 1, -1);

// Ініціалізація графа за варіантом 5
void initGraph() {
    graph[1] = {{2, 4}, {3, 5}, {4, 4}, {5, 2}};
    graph[2] = {{6, 3}, {3, 4}};
    graph[3] = {{6, 1}, {7, 3}, {4, 1}};
    graph[4] = {{7, 4}, {8, 5}};
    graph[5] = {{8, 2}, {4, 5}};
    graph[6] = {{9, 3}, {10, 6}, {7, 6}};
    graph[7] = {{10, 7}, {11, 4}, {8, 7}};
    graph[8] = {{11, 4}, {12, 4}};
    graph[9] = {{10, 7}, {13, 6}};
    graph[10] = {{13, 4}, {14, 7}};
    graph[11] = {{14, 8}, {12, 9}};
    graph[12] = {{15, 10}};
    graph[13] = {{16, 5}};
    graph[14] = {{15, 2}, {16, 4}};
    graph[15] = {{16, 2}};
}

// ДП для пошуку найкоротших шляхів
map<int, int> findShortestPaths() {
    map<int, int> dist;

    for (int v = 1; v <= V; v++) dist[v] = INF;
    dist[1] = 0;

    for (int u = 1; u <= V; u++) {
        if (dist[u] == INF) continue;
        for (const Edge& e : graph[u]) {
            if (dist[u] + e.weight < dist[e.to]) {
                dist[e.to] = dist[u] + e.weight;
                parent[e.to] = u;
            }
        }
    }
    return dist;
}

// Відновлення шляху
void printPath(int target) {
    vector<int> path;
    for (int v = target; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    for (int i = path.size() - 1; i >= 0; i--) {
        cout << path[i] << (i > 0 ? " -> " : "");
    }
}

// Виведення відстаней
void printDistances(const map<int, int>& dist, const string& title) {
    cout << title << endl;
    for (const auto& p : dist) {
        cout << "  Вершина " << p.first << " -> " << p.second << endl;
    }
}

// Видалення парних відстаней
void removeEven(map<int, int>& dist) {
    for (auto it = dist.begin(); it != dist.end(); ) {
        if (it->second % 2 == 0) {
            it = dist.erase(it);
        } else {
            ++it;
        }
    }
}

static void find_shortest_path_dp() {
    cout << "========================================" << endl;
    cout << "НАЙКОРОТШИЙ ШЛЯХ (ДП + map)" << endl;
    cout << "========================================\n" << endl;

    initGraph();

    // 1. Пошук найкоротших шляхів
    map<int, int> dist = findShortestPaths();
    printDistances(dist, "Відстані від вершини 1:");

    // 2. Виведення найкоротшого шляху
    cout << "\nШлях 1 -> 16: ";
    printPath(16);
    cout << "\nДовжина: " << dist[16] << endl;

    // 3. Видалення парних відстаней
    cout << "\n========================================" << endl;
    cout << "ВИДАЛЕННЯ ПАРНИХ ВІДСТАНЕЙ" << endl;
    cout << "========================================\n" << endl;

    removeEven(dist);
    printDistances(dist, "Вершини з непарними відстанями:");
}


