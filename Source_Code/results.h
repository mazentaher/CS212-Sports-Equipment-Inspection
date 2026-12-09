#pragma once
#include <iostream>
#include <string>
using namespace std;

// Stack (array, LIFO): recent inspection results, used for undo
const int STACK_SIZE = 5;

struct Result {
    int equipmentId;
    int recordId;
    string condition;
};

Result stackArr[STACK_SIZE];
int top = -1;

bool isStackEmpty() {
    return top == -1;
}

bool isStackFull() {
    return top == STACK_SIZE - 1;
}

int stackSize() {
    return top + 1;
}

// when the stack is full, the oldest result is dropped to make room
void push(Result r) {
    if (isStackFull()) {
        cout << "Results stack is full. The oldest result (Record " << stackArr[0].recordId
             << ") was dropped.\n";
        for (int i = 0; i < top; i++)
            stackArr[i] = stackArr[i + 1];
        top--;
    }
    top++;
    stackArr[top] = r;
}

Result pop() {
    Result r = {-1, -1, ""};
    if (isStackEmpty()) {
        cout << "Stack Underflow! No results.\n";
        return r;
    }
    r = stackArr[top];
    top--;
    return r;
}

Result peekStack() {
    Result r = {-1, -1, ""};
    if (isStackEmpty()) {
        cout << "Stack is empty.\n";
        return r;
    }
    return stackArr[top];
}

bool equipmentInStack(int equipmentId) {
    for (int i = 0; i <= top; i++)
        if (stackArr[i].equipmentId == equipmentId)
            return true;
    return false;
}

bool recordInStack(int recordId) {
    for (int i = 0; i <= top; i++)
        if (stackArr[i].recordId == recordId)
            return true;
    return false;
}

void printResult(Result r) {
    cout << "Equipment " << r.equipmentId << " | Record " << r.recordId << " | " << r.condition << "\n";
}

void displayStack() {
    if (isStackEmpty()) {
        cout << "No recent inspection results.\n";
        return;
    }
    cout << "Recent results (latest first):\n";
    for (int i = top; i >= 0; i--) {
        cout << "  " << top - i + 1 << ". ";
        printResult(stackArr[i]);
    }
    cout << "Size: " << stackSize() << " / " << STACK_SIZE << "\n";
}
