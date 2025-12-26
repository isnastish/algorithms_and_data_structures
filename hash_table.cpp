//
// Created by Alexey Yevtushenko on 2025-12-26.
//

#include <iostream>

using namespace std;

class HashNode {
    int key;
    int value;
    HashNode* next;
    HashNode* previous;

    HashNode() {
        next = nullptr;
        previous = nullptr;
    }

    friend class HashTable;
};

class HashTable {
    unsigned int collisions;
    unsigned int tSize;
    unsigned int filled;
    HashNode** table;

    unsigned int hash(int key) {
        unsigned int hashRes = key + 2147483648;
        hashRes = (unsigned int)~hashRes;
        hashRes = hashRes * 31 + 16;
        return hashRes % tSize;
    }

    void retToBegin(unsigned int index) {
        while (table[index]->previous != nullptr) {
            table[index] = table[index]->previous;
        }
    }

public:
    const static int HT_NULL;

    HashTable(unsigned int size) {
        if (size <= 0) {
            cout << "Creating object HashTable error!" << endl;
            exit(1);
        } else {
            tSize = size;
            filled = 0;
            collisions = 0;

            table = new HashNode*[tSize];

            for (unsigned int i = 0; i < tSize; i++) {
                table[i] = new HashNode;
                table[i]->key = HT_NULL;
            }
        }
    }

    ~HashTable() {
        for (unsigned int i = 0; i < tSize; i++) {
            while (table[i]->next != nullptr) {
                table[i] = table[i]->next;
                delete table[i]->previous;
            }
            delete table[i];
        }
        delete[] table;
    }

    bool add(int key, int value) {
        unsigned int index = hash(key);

        if (filled == tSize) {
            return false;
        } else if (table[index]->key == HT_NULL) {
            table[index]->value = value;
            table[index]->key = key;
            filled++;
        } else {
            bool doSearch = true;

            do {
                if (table[index]->key == key) {
                    table[index]->value = value;
                    retToBegin(index);
                    filled++;
                    return true;
                }

                if (table[index]->next != nullptr) {
                    table[index] = table[index]->next;
                } else {
                    doSearch = false;
                }
            } while (doSearch);

            table[index]->next = new HashNode;
            table[index]->next->value = value;
            table[index]->next->key = key;
            table[index]->next->previous = table[index];

            retToBegin(index);
            filled++;
            collisions++;
        }

        return true;
    }

    bool del(int key) {
        unsigned int index = hash(key);

        if (table[index]->key == HT_NULL) {
            return false;
        } else {
            bool doSearch = true;

            do {
                if (table[index]->key == key) {
                    if (table[index]->next == nullptr && table[index]->previous == nullptr) {
                        table[index]->value = HT_NULL;
                        table[index]->key = HT_NULL;
                    } else if (table[index]->next == nullptr) {
                        table[index] = table[index]->previous;
                        delete table[index]->next;
                        table[index]->next = nullptr;
                        collisions--;
                        retToBegin(index);
                    } else if (table[index]->previous == nullptr) {
                        table[index] = table[index]->next;
                        delete table[index]->previous;
                        table[index]->previous = nullptr;
                        collisions--;
                    } else {
                        table[index]->previous->next = table[index]->next->previous;
                        table[index]->next->previous = table[index]->previous->next;
                        table[index] = table[index]->previous;
                        retToBegin(index);
                        collisions--;
                    }

                    filled--;
                    return true;
                }

                if (table[index]->next != nullptr) {
                    table[index] = table[index]->next;
                } else {
                    doSearch = false;
                }
            } while (doSearch);

            return false;
        }
    }

    int find(int key) {
        if (filled == 0) {
            return HT_NULL;
        } else {
            unsigned int index = hash(key);
            bool doSearch = true;

            do {
                if (table[index]->key == key) {
                    return table[index]->value;
                }

                if (table[index]->next != nullptr) {
                    table[index] = table[index]->next;
                } else {
                    doSearch = false;
                }
            } while (doSearch);

            return HT_NULL;
        }
    }

    int getCollValue() const {
        return collisions;
    }

    int getFilled() const {
        return filled;
    }

    int getSize() const {
        return tSize;
    }
};

constexpr int HashTable::HT_NULL = -2147483647;
constexpr int HT_SIZE = (5 * 5 + 50) * 75 / 100;
constexpr int HT_KEY_BEGIN = 0;

static void test_hash_table() {
    int searchValue;

    HashTable hashTable(HT_SIZE + 500000);

    srand(time(NULL));

    for (int i = 0; i < HT_SIZE; i++) {
        hashTable.add(i, rand());
    }

    for (int i = 0; i < HT_SIZE; i++) {
        if (hashTable.find(i) % 2 == 0) {
            hashTable.del(i);
        }
    }

    cout << "_______________Hash table_______________\n" << endl;
    cout << "\t       key -> value" << endl;

    for (int i = 0; i < HT_SIZE; i++) {
        searchValue = hashTable.find(i);

        if (searchValue != HashTable::HT_NULL) {
            cout << "\t\t" << i << " -> " << searchValue << endl;
        }
    }

    cout << "\n________" << hashTable.getCollValue() << " collisions in "
         << hashTable.getFilled() << " elements________" << endl;
}
