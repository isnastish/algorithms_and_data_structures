//
// Created by Alexey Yevtushenko on 2025-12-26.
//

#include <iostream>
#include <string>

using namespace std;

struct Tree {
    string key{};
    string value{};
    Tree* left = nullptr;
    Tree* right = nullptr;
};

void printNode(const Tree* node) {
    if (node != NULL) {
        if (node->left != NULL) {
            printNode(node->left);
        }

        cout << "Name: " << node->key << ", Phone: " << node->value << endl;

        if (node->right != NULL) {
            printNode(node->right);
        }
    }
}

Tree* insertNode(Tree* node, string _key, string _value) {
    if (node == NULL) {
        node = new Tree();
        if (node != NULL) {
            node->key = _key;
            node->value = _value;
            node->left = node->right = NULL;
        }
        return node;
    }

    if (_key.length() < node->key.length()) {
        node->left = insertNode(node->left, _key, _value);
    } else {
        node->right = insertNode(node->right, _key, _value);
    }
    return node;
}

string searchName(Tree* node, string _key) {
    if (node == NULL) {
        return "Phone number not found";
    }
    if (_key == node->key) {
        return "Phone number found: " + node->value;
    }
    if (_key.length() < node->key.length()) {
        return searchName(node->left, _key);
    } else {
        return searchName(node->right, _key);
    }
}

void clearNode(Tree* node) {
    if (node != NULL) {
        if (node->left != NULL) {
            clearNode(node->left);
        }

        if (node->right != NULL) {
            clearNode(node->right);
        }

        delete node;
    }
}

Tree* deleteNode(Tree* node, string _key) {
    if (node == NULL)
        return node;

    if (_key == node->key) {
        Tree* tmp;
        if (node->right == NULL) {
            tmp = node->left;
        } else {
            Tree* ptr = node->right;
            if (ptr->left == NULL) {
                ptr->left = node->left;
                tmp = ptr;
            } else {
                Tree* pmin = ptr->left;
                while (pmin->left != NULL) {
                    ptr = pmin;
                    pmin = ptr->left;
                }
                ptr->left = pmin->right;
                pmin->left = node->left;
                pmin->right = node->right;
                tmp = pmin;
            }
        }

        delete node;
        return tmp;
    } else if (_key.length() < node->key.length()) {
        node->left = deleteNode(node->left, _key);
    } else {
        node->right = deleteNode(node->right, _key);
    }
    return node;
}

static void test_binary_tree() {
    Tree* tree = NULL;
    string name, phoneNumber;

    cout << "Fill tree about students" << endl;
    int size;
    cout << "Enter how many students to add information: ";
    cin >> size;

    for (int i = 0; i < size; ++i) {
        cout << i + 1 << ")-------------" << endl;
        cout << "Student's name: ";
        cin >> name;
        cout << "Phone number: ";
        cin >> phoneNumber;
        tree = insertNode(tree, name, phoneNumber);
    }

    int choice = 0;

    while (choice != 5) {
        cout << "\n========================================" << endl;
        cout << "1 - Print all sorted names and phone numbers" << endl;
        cout << "2 - Add student's name and phone number" << endl;
        cout << "3 - Find phone number by student's name" << endl;
        cout << "4 - Delete student's name and phone number" << endl;
        cout << "5 - Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1) {
            printNode(tree);
        } else if (choice == 2) {
            cout << "Enter student's name: ";
            cin >> name;
            cout << "Enter phone number: ";
            cin >> phoneNumber;
            tree = insertNode(tree, name, phoneNumber);
            cout << "Added!" << endl;
        } else if (choice == 3) {
            cout << "Enter student's name to find his number: ";
            cin >> name;
            cout << searchName(tree, name) << endl;
        } else if (choice == 4) {
            cout << "Enter student's name which you want to delete: ";
            cin >> name;
            tree = deleteNode(tree, name);
            cout << "Deleted!" << endl;
        } else if (choice == 5) {
            cout << "Goodbye!" << endl;
        } else {
            cout << "Invalid choice. Try again." << endl;
        }
    }

    clearNode(tree);
}
