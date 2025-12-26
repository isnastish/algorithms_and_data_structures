//
// Created by Alexey Yevtushenko on 2025-12-25.
//

#include <iostream>
#include <ostream>
#include <ctime>
#include <cmath>

const constexpr int32_t MAX_SIZE = 5 * 5 + 50;

using namespace std;

struct Stack {
	int size, top = -1;
	int elems[MAX_SIZE];
};

void push(Stack* stack, int d) {
	stack->top++;
	stack->elems[stack->top] = d;
}

int pop(Stack* stack) {
	int r = stack->elems[stack->top];
	stack->elems[stack->top] = 0;
	stack->top--;
	cout << r << endl;
	return r;
}

int size(Stack* stack) {
	stack->size = stack->top + 1;
	return stack->size;
}

int back(Stack* stack) {
	return stack->elems[stack->top];
}

void show(Stack* stack, int size) {
	for (int i = 0; i < size; i++) {
		cout << stack->elems[i] << " ";
	}
	cout << endl << endl;
}

void search_count(Stack *stack, int32_t &paired, int32_t &unpaired) {
	for (int i = 0; i < MAX_SIZE; i++) {
		if (stack->elems[i] % 2 == 0) {
			paired++;
		}
		else unpaired++;
	}
}

void fill_stack(Stack* stack, Stack* f_stack, int it) {
	int j = 0;
	for (int i = 0; i < MAX_SIZE; i++) {
		if (it == 1) {
			if (stack->elems[i] % 2 != 0) {
				f_stack->elems[j++] = stack->elems[i];
				f_stack->top++;
			}
		}
		else if(it == 2) {
			if (stack->elems[i] % 2 == 0) {
				f_stack->elems[j++] = stack->elems[i];
				f_stack->top++;
			}
		}
	}
}

static void test_stack() {
	int32_t paired_count = 0, unpaired_count = 0;
	srand(time(NULL));
	Stack stack[MAX_SIZE];

	cout << "\t\t__________Stack with random numbers__________" << endl;
	for (int i = 0; i < MAX_SIZE; i++) {
		push(stack, rand() % 1000 + 1);
	}
	show(stack, MAX_SIZE);
	cout << endl;

	search_count(stack, paired_count, unpaired_count);

	Stack* firstNewStack = new Stack[paired_count];
	Stack* secondNewStack = new Stack[unpaired_count];
	fill_stack(stack, secondNewStack,1);
	fill_stack(stack, firstNewStack,2);

	cout << "\t\t__________Stack with paired numbers__________" << endl;
	show(firstNewStack, paired_count);
	cout << "Last element of paired stack: " << back(firstNewStack) << endl;
	cout << "Size of paired stack: " << size(firstNewStack) << endl;
	cout << endl;


	cout << "\t\t__________Stack with unpaired numbers__________" << endl;
	show(secondNewStack, unpaired_count);
	cout << "Last element of unpaired stack: " << back(secondNewStack) << endl;
	cout << "Size of unpaired stack: " << size(secondNewStack) << endl;
	cout << endl;
}
