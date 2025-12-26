//
// Created by Alexey Yevtushenko on 2025-12-26.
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

Stats insertionSort(vector<int>& arr) {
    Stats s = {0, 0, 0};
    int n = arr.size();

    auto start = chrono::high_resolution_clock::now();

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        s.assignments++;
        int j = i - 1;

        while (j >= 0) {
            s.comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                s.assignments++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
        s.assignments++;
    }

    auto end = chrono::high_resolution_clock::now();
    s.time_ms = chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000.0;

    return s;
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

static void test_insertion_sort() {
    srand(time(NULL));

    int sizes[] = {10, 100, 1000, 5000, 10000};

    cout << "INSERTION SORT ANALYSIS\n" << endl;

    for (int n : sizes) {
        vector<int> arr1 = generateRandom(n);
        vector<int> arr2 = generateAscending(n);
        vector<int> arr3 = generateDescending(n);

        printStats(n, "Random    ", insertionSort(arr1));
        printStats(n, "Ascending ", insertionSort(arr2));
        printStats(n, "Descending", insertionSort(arr3));
        cout << endl;
    }

    cout << "CONCLUSIONS:" << endl;
    cout << "- Ascending (sorted): O(n) - best case" << endl;
    cout << "- Descending (reverse): O(n^2) - worst case" << endl;
    cout << "- Random: O(n^2) - average case" << endl;
}

