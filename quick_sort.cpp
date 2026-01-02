//
// Created by Alexey Yevtushenko on 2026-01-01.
//
#include <iostream>
#include <vector>
#include <chrono>

using namespace std;

struct Stats {
    long long comparisons;
    long long assignments;
    double time_ms;
};

Stats stats;

int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    stats.assignments++;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        stats.comparisons++;
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            stats.assignments += 3;
        }
    }

    swap(arr[i + 1], arr[high]);
    stats.assignments += 3;
    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

Stats runQuickSort(vector<int>& arr) {
    stats = {0, 0, 0};

    auto start = chrono::high_resolution_clock::now();
    quickSort(arr, 0, arr.size() - 1);
    auto end = chrono::high_resolution_clock::now();

    stats.time_ms = chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000.0;
    return stats;
}

vector<int> generateRandom(int n) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++) arr[i] = rand() % 10000;
    return arr;
}

vector<int> generateAscending(int n) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++) arr[i] = i;
    return arr;
}

vector<int> generateDescending(int n) {
    vector<int> arr(n);
    for (int i = 0; i < n; i++) arr[i] = n - i;
    return arr;
}

void printStats(int n, string type, Stats s) {
    cout << "n=" << n << " | " << type << " | "
         << "Cmp: " << s.comparisons << " | "
         << "Asgn: " << s.assignments << " | "
         << "Time: " << s.time_ms << " ms" << endl;
}

static void test_quick_sort() {
    srand(time(NULL));

    int sizes[] = {10, 100, 1000, 5000, 10000};

    cout << "QUICK SORT ANALYSIS\n" << endl;

    for (int n : sizes) {
        vector<int> arr1 = generateRandom(n);
        vector<int> arr2 = generateAscending(n);
        vector<int> arr3 = generateDescending(n);

        printStats(n, "Random    ", runQuickSort(arr1));
        printStats(n, "Ascending ", runQuickSort(arr2));
        printStats(n, "Descending", runQuickSort(arr3));
        cout << endl;
    }

    cout << "CONCLUSIONS:" << endl;
    cout << "- Average time complexity: O(n log n)" << endl;
    cout << "- Worst case (sorted input): O(n^2)" << endl;
    cout << "- Space complexity: O(log n) - recursive stack" << endl;
    cout << "- Not a stable sorting algorithm" << endl;
    cout << "- Very fast on random data, slower on sorted data" << endl;
    cout << "- Pivot selection affects performance significantly" << endl;

 }