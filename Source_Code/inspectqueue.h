#pragma once
#include <iostream>
using namespace std;

// Circular queue (array, FIFO): equipment IDs waiting for inspection
const int QUEUE_SIZE = 5;

int queueArr[QUEUE_SIZE];
int front = -1, rear = -1;

bool isQueueEmpty() {
    return front == -1;
}

bool isQueueFull() {
    return (rear + 1) % QUEUE_SIZE == front;
}

int queueSize() {
    if (isQueueEmpty())
        return 0;
    return (rear - front + QUEUE_SIZE) % QUEUE_SIZE + 1;
}

void enqueue(int id) {
    if (isQueueFull()) {
        cout << "Queue Overflow! The queue is full.\n";
        return;
    }
    if (front == -1)
        front = 0;
    rear = (rear + 1) % QUEUE_SIZE;
    queueArr[rear] = id;
}

int dequeue() {
    if (isQueueEmpty()) {
        cout << "Queue Underflow! The queue is empty.\n";
        return -1;
    }
    int id = queueArr[front];
    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % QUEUE_SIZE;
    return id;
}

int peekQueue() {
    if (isQueueEmpty()) {
        cout << "Queue is empty.\n";
        return -1;
    }
    return queueArr[front];
}

bool inQueue(int id) {
    for (int i = 0; i < queueSize(); i++)
        if (queueArr[(front + i) % QUEUE_SIZE] == id)
            return true;
    return false;
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "No equipment is waiting for inspection.\n";
        return;
    }
    cout << "Waiting for inspection (front -> rear):\n";
    for (int i = 0; i < queueSize(); i++) {
        int index = (front + i) % QUEUE_SIZE;
        cout << "  " << i + 1 << ". Equipment " << queueArr[index] << "  (slot " << index << ")\n";
    }
    cout << "Size: " << queueSize() << " / " << QUEUE_SIZE << (isQueueFull() ? "  (queue is full)" : "") << "\n";
}
