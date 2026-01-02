/*
* Activity Selection Problem - Greedy Algorithm
 *
 * Algorithm:
 * 1. Sort activities by finish time
 * 2. Select first activity
 * 3. For each next: if start >= last finish, add it
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Activity {
    int id;
    int start;
    int finish;
};

bool compareByFinish(const Activity& a, const Activity& b) {
    return a.finish < b.finish;
}

vector<Activity> greedyActivitySelection(vector<Activity>& activities) {
    vector<Activity> selected;
    sort(activities.begin(), activities.end(), compareByFinish);

    selected.push_back(activities[0]);
    int lastFinish = activities[0].finish;

    for (int i = 1; i < activities.size(); i++) {
        if (activities[i].start >= lastFinish) {
            selected.push_back(activities[i]);
            lastFinish = activities[i].finish;
        }
    }
    return selected;
}

static void run_greedy_algorithm() {
    // Input: (1,5), (4,7), (3,6), (5,8), (9,11), (10,13), (12,15),
    //        (11,13), (8,10), (7,9), (5,11), (10,12), (3,4)
    vector<Activity> activities = {
        {1,  1,  5},  {2,  4,  7},  {3,  3,  6},  {4,  5,  8},
        {5,  9,  11}, {6,  10, 13}, {7,  12, 15}, {8,  11, 13},
        {9,  8,  10}, {10, 7,  9},  {11, 5,  11}, {12, 10, 12},
        {13, 3,  4}
    };

    cout << "ACTIVITY SELECTION PROBLEM\n" << endl;

    cout << "Input: " << activities.size() << " activities" << endl;

    vector<Activity> selected = greedyActivitySelection(activities);

    cout << "\nSelected " << selected.size() << " activities:" << endl;
    for (const auto& a : selected) {
        cout << "  Activity " << a.id << ": [" << a.start << ", " << a.finish << ")" << endl;
    }

    cout << "\nConclusion: Greedy selection by earliest finish time." << endl;
    cout << "Time complexity: O(n log n)" << endl;
}
