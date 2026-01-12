//
// Created by Alexey Yevtushenko on 2026-01-02.
//

/*
 * Динамічне програмування: максимальний приз мандрівника
 * Мандрівник рухається з лівого верхнього кута до правого нижнього
 * Дозволені рухи: вправо або вниз
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int N = 8;

// Ігрове середовище (шахівниця з призами)
int grid[N][N] = {
    { 3, -1,  4,  4, -2, -3,  4,  6},
    {-1,  3, -2, -1,  6,  2, -3,  3},
    { 2, -1,  5,  3, -1,  2, -1,  3},
    { 1, -1,  5,  3,  3, -4, -4,  7},
    {-2,  3, -2,  6, -5,  1, -3, -4},
    {-3, -1, -1, -5,  3,  1, -3, -2},
    {-2, -2, -2,  3, -2,  3, -1, -3},
    { 4, -2, -2, -2, -2, -1,  4,  3}
};

// Таблиця ДП: dp[i][j] = максимальний приз для досягнення клітинки (i,j)
int dp[N][N];

// Напрямок руху для відновлення шляху: 0 = зверху, 1 = зліва
int path[N][N];

// Обчислення максимального призу методом ДП
int findMaxPrize() {
    // Базовий випадок: стартова клітинка
    dp[0][0] = grid[0][0];

    // Перший рядок: можна прийти тільки зліва
    for (int j = 1; j < N; j++) {
        dp[0][j] = dp[0][j-1] + grid[0][j];
        path[0][j] = 1; // прийшли зліва
    }

    // Перший стовпець: можна прийти тільки зверху
    for (int i = 1; i < N; i++) {
        dp[i][0] = dp[i-1][0] + grid[i][0];
        path[i][0] = 0; // прийшли зверху
    }

    // Решта клітинок: вибираємо максимум з двох варіантів
    for (int i = 1; i < N; i++) {
        for (int j = 1; j < N; j++) {
            if (dp[i-1][j] > dp[i][j-1]) {
                dp[i][j] = dp[i-1][j] + grid[i][j];
                path[i][j] = 0; // прийшли зверху
            } else {
                dp[i][j] = dp[i][j-1] + grid[i][j];
                path[i][j] = 1; // прийшли зліва
            }
        }
    }

    return dp[N-1][N-1];
}

// Відновлення оптимального шляху
vector<pair<int,int>> reconstructPath() {
    vector<pair<int,int>> result;
    int i = N - 1, j = N - 1;

    while (i > 0 || j > 0) {
        result.push_back({i, j});
        if (i == 0) j--;
        else if (j == 0) i--;
        else if (path[i][j] == 0) i--;
        else j--;
    }
    result.push_back({0, 0});

    reverse(result.begin(), result.end());
    return result;
}

// Виведення матриці
void printGrid() {
    cout << "Ігрове середовище (шахівниця):" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%3d ", grid[i][j]);
        }
        cout << endl;
    }
}

// Виведення таблиці ДП
void printDP() {
    cout << "\nТаблиця ДП (максимальні призи):" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%3d ", dp[i][j]);
        }
        cout << endl;
    }
}

// Виведення шляху
void printPath(const vector<pair<int,int>>& pathVec) {
    cout << "\nОптимальний шлях:" << endl;
    for (int i = 0; i < pathVec.size(); i++) {
        cout << "(" << pathVec[i].first << "," << pathVec[i].second << ")";
        if (i < pathVec.size() - 1) cout << " -> ";
    }
    cout << endl;

    // Виведення призів на шляху
    cout << "\nПризи на шляху: ";
    int sum = 0;
    for (const auto& p : pathVec) {
        int prize = grid[p.first][p.second];
        cout << prize << " ";
        sum += prize;
    }
    cout << "\nСума: " << sum << endl;
}

// Візуалізація шляху на шахівниці
void visualizePath(const vector<pair<int,int>>& pathVec) {
    cout << "\nВізуалізація шляху (* = шлях):" << endl;

    // Позначаємо клітинки шляху
    bool onPath[N][N] = {false};
    for (const auto& p : pathVec) {
        onPath[p.first][p.second] = true;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (onPath[i][j]) {
                printf("[%2d]", grid[i][j]);
            } else {
                printf(" %2d ", grid[i][j]);
            }
        }
        cout << endl;
    }
}

static void find_max_prize_db() {
    cout << "========================================" << endl;
    cout << "МАКСИМАЛЬНИЙ ПРИЗ МАНДРІВНИКА (ДП)" << endl;
    cout << "========================================\n" << endl;

    printGrid();

    int maxPrize = findMaxPrize();

    printDP();

    vector<pair<int,int>> optimalPath = reconstructPath();

    cout << "\n========================================" << endl;
    cout << "РЕЗУЛЬТАТ" << endl;
    cout << "========================================" << endl;
    cout << "Максимальний приз: " << maxPrize << endl;

    printPath(optimalPath);
    visualizePath(optimalPath);
}

