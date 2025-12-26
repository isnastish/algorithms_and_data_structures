//
// Created by Alexey Yevtushenko on 2025-12-26.
//
#include <iostream>

using namespace std;

constexpr int64_t QUEUE_MAX_SIZE = 5 * 5 + 50;

struct Queue {
    int size;
    int first = -1;
    int last = -1;
    int elems[QUEUE_MAX_SIZE];
};

void qstore(Queue* queue, int x) {
    if (queue->first == -1) {
        queue->first++;
    }

    queue->last++;
    queue->elems[queue->last] = x;
}

int qretrieve(Queue* queue) {
    int r = queue->elems[queue->first];

    queue->elems[queue->first] = 0;
    queue->first++;

    return r;
}

void outputQueue(Queue* queue) {
    for (int i = queue->first; i < QUEUE_MAX_SIZE; i++) {
        if (i == QUEUE_MAX_SIZE / 2) {
            cout << endl;
        }
        cout << queue->elems[i] << " ";
    }
    cout << endl;
}

void fillRandom(Queue* queue) {
    for (int i = queue->first; i < QUEUE_MAX_SIZE; i++) {
        qstore(queue, rand() % 100 + 1);
    }
}

bool checkPrimeOrNatural(Queue* queue, int x) {
    if (x == 1) {
        return false;
    }

    for (int j = 2; j <= sqrt(x); j++) {
        if (x % j == 0) {
            return false;
        }
    }
    return true;
}


static void test_queue() {
    srand(time(NULL));

    Queue queue[QUEUE_MAX_SIZE];
    fillRandom(queue);

    cout << "\t\t\t_________________Queue_________________" << endl;
    outputQueue(queue);

    cout << endl;
    cout << "\t\t\t_________________Prime number_________________" << endl;
    cout << "| ";

    for (int i = queue->first; i < QUEUE_MAX_SIZE; i++) {
        if (checkPrimeOrNatural(queue, queue->elems[i])) {
            cout << queue->elems[i] << " ";
        }
    }
    cout <<" |"<< endl;
}
