#pragma once
#include <iostream>
#include <string>
using namespace std;

const int MAX_RECORDS = 10;

struct Record {
    int recordId;
    int equipmentId;
    string condition;
    string inspector;
    Record* next;
};

Record* head = NULL;
int recordCount = 0;
int nextRecordId = 1;

bool isListFull() {
    return recordCount == MAX_RECORDS;
}

Record* insertRecord(int equipmentId, string condition, string inspector) {
    if (isListFull()) {
        cout << "Record list is full (" << MAX_RECORDS << " records).\n";
        return NULL;
    }
    Record* r = new Record;
    r->recordId = nextRecordId;
    nextRecordId++;
    r->equipmentId = equipmentId;
    r->condition = condition;
    r->inspector = inspector;
    r->next = NULL;
    if (head == NULL) {
        head = r;
    } else {
        Record* current = head;
        while (current->next != NULL)
            current = current->next;
        current->next = r;
    }
    recordCount++;
    return r;
}

Record* findRecord(int recordId) {
    Record* current = head;
    while (current != NULL) {
        if (current->recordId == recordId)
            return current;
        current = current->next;
    }
    return NULL;
}

bool deleteRecord(int recordId) {
    if (head == NULL)
        return false;
    if (head->recordId == recordId) {
        Record* temp = head;
        head = head->next;
        delete temp;
        recordCount--;
        return true;
    }
    Record* prev = head;
    while (prev->next != NULL && prev->next->recordId != recordId)
        prev = prev->next;
    if (prev->next == NULL)
        return false;
    Record* temp = prev->next;
    prev->next = temp->next;
    delete temp;
    recordCount--;
    return true;
}

int countRecordsOf(int equipmentId) {
    int count = 0;
    for (Record* current = head; current != NULL; current = current->next)
        if (current->equipmentId == equipmentId)
            count++;
    return count;
}

void printRecord(Record* r) {
    cout << "  Record " << r->recordId << " | Equipment " << r->equipmentId << " | "
         << r->condition << " | Inspector: " << r->inspector << "\n";
}

int searchRecords(int equipmentId) {
    int found = 0;
    for (Record* current = head; current != NULL; current = current->next) {
        if (current->equipmentId == equipmentId) {
            printRecord(current);
            found++;
        }
    }
    return found;
}

void displayRecords() {
    if (head == NULL) {
        cout << "No condition records yet.\n";
        return;
    }
    cout << "Condition records (inspection order):\n";
    for (Record* current = head; current != NULL; current = current->next)
        printRecord(current);
    cout << "Count: " << recordCount << " / " << MAX_RECORDS << "\n";
}

void deleteList() {
    while (head != NULL) {
        Record* temp = head;
        head = head->next;
        delete temp;
    }
    recordCount = 0;
}
