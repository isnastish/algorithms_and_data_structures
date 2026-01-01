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

void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        stats.comparisons++;
        if (arr[left] > arr[largest]) {
            largest = left;
        }
    }

    if (right < n) {
        stats.comparisons++;
        if (arr[right] > arr[largest]) {
            largest = right;
        }
    }

    if (largest != i) {
        swap(arr[i], arr[largest]);
        stats.assignments += 3;
        heapify(arr, n, largest);
    }
}

void heapSort(vector<int>& arr) {
    int n = arr.size();

    // Build max heap
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    // Extract elements from heap
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        stats.assignments += 3;
        heapify(arr, i, 0);
    }
}

Stats runHeapSort(vector<int>& arr) {
    stats = {0, 0, 0};

    auto start = chrono::high_resolution_clock::now();
    heapSort(arr);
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

static void test_heap_sort() {
    srand(time(NULL));

    int sizes[] = {10, 100, 1000, 5000, 10000};

    cout << "HEAP SORT ANALYSIS\n" << endl;

    for (int n : sizes) {
        vector<int> arr1 = generateRandom(n);
        vector<int> arr2 = generateAscending(n);
        vector<int> arr3 = generateDescending(n);

        printStats(n, "Random    ", runHeapSort(arr1));
        printStats(n, "Ascending ", runHeapSort(arr2));
        printStats(n, "Descending", runHeapSort(arr3));
        cout << endl;
    }

    cout << "CONCLUSIONS:" << endl;
    cout << "- Time complexity: O(n log n) for all cases" << endl;
    cout << "- Space complexity: O(1) - in-place sorting" << endl;
    cout << "- Not a stable sorting algorithm" << endl;
    cout << "- Performance is consistent regardless of input order" << endl;
    cout << "- Efficient for large datasets with limited memory" << endl;
}