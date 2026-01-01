//
// Created by Alexey Yevtushenko on 2025-12-26.
//


#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>

using namespace std;

struct Stats {
    long long comparisons;
    long long assignments;
    double time_ms;
};

Stats stats;

void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
        stats.assignments++;
    }
    for (int i = 0; i < n2; i++) {
        R[i] = arr[mid + 1 + i];
        stats.assignments++;
    }

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        stats.comparisons++;
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        stats.assignments++;
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        stats.assignments++;
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        stats.assignments++;
        j++;
        k++;
    }
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

Stats runMergeSort(vector<int>& arr) {
    stats = {0, 0, 0};

    auto start = chrono::high_resolution_clock::now();
    mergeSort(arr, 0, arr.size() - 1);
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

static void test_merge_sort() {
    srand(time(NULL));

    int sizes[] = {10, 100, 1000, 5000, 10000};

    cout << "MERGE SORT ANALYSIS\n" << endl;

    for (int n : sizes) {
        vector<int> arr1 = generateRandom(n);
        vector<int> arr2 = generateAscending(n);
        vector<int> arr3 = generateDescending(n);

        printStats(n, "Random    ", runMergeSort(arr1));
        printStats(n, "Ascending ", runMergeSort(arr2));
        printStats(n, "Descending", runMergeSort(arr3));
        cout << endl;
    }

    cout << "CONCLUSIONS:" << endl;
    cout << "- Time complexity: O(n log n) for all cases" << endl;
    cout << "- Space complexity: O(n) - requires extra memory" << endl;
    cout << "- Stable sorting algorithm" << endl;
    cout << "- Performance is consistent regardless of input order" << endl;
}

