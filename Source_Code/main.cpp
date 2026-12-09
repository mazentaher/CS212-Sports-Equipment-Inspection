#include <iostream>
#include <string>
#include "equipment.h"
#include "conditions.h"
#include "inspectqueue.h"
#include "results.h"
#include "sortsearch.h"
using namespace std;

bool inputEnded = false;   // becomes true at end of input (EOF)

// ---------- input helpers ----------

bool readLine(string& line) {
    if (inputEnded || !getline(cin, line)) {
        inputEnded = true;
        line = "";
        return false;
    }
    return true;
}

string trim(string s) {
    size_t first = s.find_first_not_of(" \t\r");
    if (first == string::npos)
        return "";
    size_t last = s.find_last_not_of(" \t\r");
    return s.substr(first, last - first + 1);
}

// the whole line must be one whole number (up to 9 digits)
int readNumber() {
    string line;
    while (readLine(line)) {
        line = trim(line);
        size_t start = (line.length() > 0 && line[0] == '-') ? 1 : 0;
        bool ok = line.length() > start && line.length() - start <= 9;
        for (size_t i = start; i < line.length() && ok; i++)
            if (line[i] < '0' || line[i] > '9')
                ok = false;
        if (ok)
            return stoi(line);
        cout << "Invalid number. Enter a whole number (up to 9 digits): ";
    }
    return 0;
}

int readId() {
    int id = readNumber();
    while (!inputEnded && id <= 0) {
        cout << "ID must be a positive number: ";
        id = readNumber();
    }
    return id;
}

// one word, letters only, saved as "Football" (first letter capital)
string readWord() {
    string line;
    while (readLine(line)) {
        line = trim(line);
        bool letters = true;
        for (size_t i = 0; i < line.length(); i++) {
            char ch = line[i];
            if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')))
                letters = false;
        }
        if (line == "")
            cout << "Input cannot be empty. Enter one word: ";
        else if (line.find(' ') != string::npos || line.find('\t') != string::npos)
            cout << "Please enter one word only: ";
        else if (!letters)
            cout << "Use letters only (A-Z): ";
        else if (line.length() > 20)
            cout << "Too long (max 20 letters): ";
        else {
            for (size_t i = 0; i < line.length(); i++) {
                if (i == 0 && line[i] >= 'a' && line[i] <= 'z')
                    line[i] = (char)(line[i] - 'a' + 'A');
                else if (i > 0 && line[i] >= 'A' && line[i] <= 'Z')
                    line[i] = (char)(line[i] - 'A' + 'a');
            }
            return line;
        }
    }
    return "";
}

string readCondition() {
    string c = readWord();
    while (!inputEnded && c != "Good" && c != "Fair" && c != "Damaged") {
        cout << "Condition must be Good, Fair or Damaged: ";
        c = readWord();
    }
    return c;
}

// ---------- equipment (BST) ----------

void addEquipment() {
    cout << "Enter equipment ID: ";
    int id = readId();
    if (inputEnded)
        return;
    if (searchEquipment(root, id) != NULL) {
        cout << "Equipment ID " << id << " already exists. Duplicate IDs are not allowed.\n";
        return;
    }
    cout << "Enter name (one word, e.g. Football): ";
    string name = readWord();
    cout << "Enter sport/type (one word, e.g. Soccer): ";
    string type = readWord();
    if (inputEnded)
        return;
    root = insertEquipment(root, newEquipment(id, name, type));
    cout << "Equipment " << id << " added. Status: Available\n";
}

void findEquipment() {
    if (root == NULL) {
        cout << "No equipment yet.\n";
        return;
    }
    cout << "Enter equipment ID: ";
    int id = readId();
    if (inputEnded)
        return;
    Equipment* e = searchEquipment(root, id);
    if (e == NULL) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    printEquipment(e);
    cout << "  Condition records: " << countRecordsOf(id) << "\n";
}

void updateEquipment() {
    if (root == NULL) {
        cout << "No equipment yet.\n";
        return;
    }
    cout << "Enter equipment ID: ";
    int id = readId();
    if (inputEnded)
        return;
    Equipment* e = searchEquipment(root, id);
    if (e == NULL) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    cout << "New name: ";
    string name = readWord();
    cout << "New sport/type: ";
    string type = readWord();
    if (inputEnded)
        return;
    e->name = name;
    e->type = type;
    cout << "Equipment " << id << " updated (the ID cannot change).\n";
}

void removeEquipment() {
    if (root == NULL) {
        cout << "No equipment yet.\n";
        return;
    }
    cout << "Enter equipment ID: ";
    int id = readId();
    if (inputEnded)
        return;
    if (searchEquipment(root, id) == NULL) {
        cout << "Equipment " << id << " not found.\n";
        return;
    }
    if (inQueue(id)) {
        cout << "Cannot delete: equipment " << id << " is waiting in the inspection queue.\n";
        return;
    }
    if (equipmentInStack(id)) {
        cout << "Cannot delete: equipment " << id << " has a result in recent results. Undo it first.\n";
        return;
    }
    int records = countRecordsOf(id);
    if (records > 0) {
        cout << "Cannot delete: equipment " << id << " still has " << records << " condition record(s).\n";
        return;
    }
    root = delNode(root, id);
    cout << "Equipment " << id << " deleted.\n";
}

void showTraversals() {
    if (root == NULL) {
        cout << "No equipment yet.\n";
        return;
    }
    cout << "Inorder:   ";
    inorder(root);
    cout << "\nPreorder:  ";
    preorder(root);
    cout << "\nPostorder: ";
    postorder(root);
    cout << "\n";
}

// ---------- inspection queue ----------

void sendForInspection() {
    cout << "Enter equipment ID: ";
    int id = readId();
    if (inputEnded)
        return;
    Equipment* e = searchEquipment(root, id);
    if (e == NULL) {
        cout << "Equipment " << id << " not found. Add it first.\n";
        return;
    }
    if (inQueue(id)) {
        cout << "Equipment " << id << " is already waiting for inspection.\n";
        return;
    }
    if (isQueueFull()) {
        cout << "Queue Overflow! The queue is full (" << QUEUE_SIZE << "). Inspect some equipment first.\n";
        return;
    }
    enqueue(id);
    e->status = "Waiting";
    cout << "Equipment " << id << " sent for inspection. Position: " << queueSize() << "\n";
}

void inspectNext() {
    if (isQueueEmpty()) {
        cout << "Queue Underflow! No equipment is waiting for inspection.\n";
        return;
    }
    if (isListFull()) {
        cout << "Cannot inspect: the record list is full (" << MAX_RECORDS << "). Delete an old record first.\n";
        return;
    }
    int id = peekQueue();
    cout << "Inspecting equipment " << id << " (" << searchEquipment(root, id)->name << ")\n";
    cout << "Condition (Good/Fair/Damaged): ";
    string condition = readCondition();
    cout << "Inspector name (one word): ";
    string inspector = readWord();
    if (inputEnded)
        return;
    dequeue();
    Record* r = insertRecord(id, condition, inspector);
    Result res = {id, r->recordId, condition};
    push(res);
    searchEquipment(root, id)->status = "Inspected";
    cout << "Record " << r->recordId << " saved: equipment " << id << " is " << condition << ".\n";
}

void showFront() {
    if (isQueueEmpty()) {
        cout << "No equipment is waiting for inspection.\n";
        return;
    }
    int id = peekQueue();
    cout << "Next to inspect: ";
    printEquipment(searchEquipment(root, id));
}

// ---------- condition records (linked list) ----------

void showRecordsOf() {
    if (head == NULL) {
        cout << "No condition records yet.\n";
        return;
    }
    cout << "Enter equipment ID: ";
    int id = readId();
    if (inputEnded)
        return;
    if (searchRecords(id) == 0)
        cout << "No records for equipment " << id << ".\n";
}

void removeRecord() {
    if (head == NULL) {
        cout << "No condition records yet.\n";
        return;
    }
    cout << "Enter record ID: ";
    int recordId = readId();
    if (inputEnded)
        return;
    Record* r = findRecord(recordId);
    if (r == NULL) {
        cout << "Record " << recordId << " not found.\n";
        return;
    }
    if (recordInStack(recordId)) {
        cout << "Cannot delete: record " << recordId << " is in recent results. Use undo instead.\n";
        return;
    }
    int equipmentId = r->equipmentId;
    deleteRecord(recordId);
    cout << "Record " << recordId << " deleted.\n";
    Equipment* e = searchEquipment(root, equipmentId);
    if (e != NULL && e->status == "Inspected" && countRecordsOf(equipmentId) == 0) {
        e->status = "Available";
        cout << "Equipment " << equipmentId << " has no records now. Status: Available\n";
    }
}

// ---------- recent results (stack) ----------

void showLatest() {
    if (isStackEmpty()) {
        cout << "No recent inspection results.\n";
        return;
    }
    cout << "Latest result: ";
    printResult(peekStack());
}

void undoInspection() {
    if (isStackEmpty()) {
        cout << "Nothing to undo.\n";
        return;
    }
    Result r = peekStack();
    Equipment* e = searchEquipment(root, r.equipmentId);
    if (e == NULL || findRecord(r.recordId) == NULL) {
        pop();
        cout << "The latest result is out of date and was removed. Nothing else changed.\n";
        return;
    }
    if (inQueue(r.equipmentId)) {
        cout << "Cannot undo: equipment " << r.equipmentId << " is already waiting in the queue.\n";
        return;
    }
    if (isQueueFull()) {
        cout << "Cannot undo: the inspection queue is full. Inspect some equipment first.\n";
        return;
    }
    pop();
    deleteRecord(r.recordId);
    enqueue(r.equipmentId);
    e->status = "Waiting";
    cout << "Undo done: record " << r.recordId << " removed, equipment " << r.equipmentId
         << " is back in the queue (Waiting).\n";
}

// ---------- sort and search ----------

void sortRecords() {
    if (head == NULL) {
        cout << "No condition records yet.\n";
        return;
    }
    Record* arr[MAX_RECORDS];
    int n = listToArray(arr);
    insertionSort(arr, n);
    cout << "Records sorted by condition (Insertion Sort):\n";
    for (int i = 0; i < n; i++)
        printRecord(arr[i]);
}

void searchByCondition() {
    if (head == NULL) {
        cout << "No condition records yet.\n";
        return;
    }
    cout << "Condition to find (Good/Fair/Damaged): ";
    string condition = readCondition();
    if (inputEnded)
        return;
    Record* arr[MAX_RECORDS];
    int n = listToArray(arr);
    insertionSort(arr, n);
    cout << "Binary search for " << condition << ":\n";
    int index = binarySearch(arr, n, condition);
    if (index == -1) {
        cout << "No records with condition " << condition << ".\n";
        return;
    }
    cout << "Records with condition " << condition << ":\n";
    int found = showAllMatches(arr, n, index, condition);
    cout << "Found: " << found << "\n";
}

void showSummary() {
    cout << "----- Summary -----\n";
    cout << "Equipment (BST):     " << countEquipment(root) << "  (Available " << countStatus(root, "Available")
         << ", Waiting " << countStatus(root, "Waiting") << ", Inspected " << countStatus(root, "Inspected") << ")\n";
    cout << "Inspection queue:    " << queueSize() << " / " << QUEUE_SIZE
         << (isQueueEmpty() ? "  (empty)" : "") << (isQueueFull() ? "  (full)" : "") << "\n";
    cout << "Condition records:   " << recordCount << " / " << MAX_RECORDS << "\n";
    cout << "Recent results:      " << stackSize() << " / " << STACK_SIZE
         << (isStackEmpty() ? "  (empty)" : "") << "\n";
}

void showMenu() {
    cout << "\n===== Sports Equipment Inspection System =====\n";
    cout << "--- Equipment (BST) ---\n";
    cout << " 1. Add equipment\n";
    cout << " 2. Search equipment by ID\n";
    cout << " 3. Update equipment name/type\n";
    cout << " 4. Delete equipment\n";
    cout << " 5. Show all equipment (sorted by ID)\n";
    cout << " 6. Show inorder / preorder / postorder\n";
    cout << "--- Inspection Queue ---\n";
    cout << " 7. Send equipment for inspection\n";
    cout << " 8. Inspect next equipment\n";
    cout << " 9. Show next in line\n";
    cout << "10. Show inspection queue\n";
    cout << "--- Condition Records (Linked List) ---\n";
    cout << "11. Show all condition records\n";
    cout << "12. Show records of one equipment\n";
    cout << "13. Delete a condition record\n";
    cout << "--- Recent Results (Stack) ---\n";
    cout << "14. Show recent results\n";
    cout << "15. Show latest result\n";
    cout << "16. Undo last inspection\n";
    cout << "--- Sort and Search ---\n";
    cout << "17. Sort records by condition\n";
    cout << "18. Search records by condition\n";
    cout << "19. Summary\n";
    cout << " 0. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    int choice;
    do {
        showMenu();
        choice = readNumber();
        if (inputEnded)
            break;
        switch (choice) {
        case 1: addEquipment(); break;
        case 2: findEquipment(); break;
        case 3: updateEquipment(); break;
        case 4: removeEquipment(); break;
        case 5:
            if (root == NULL)
                cout << "No equipment yet.\n";
            else
                showInorder(root);
            break;
        case 6: showTraversals(); break;
        case 7: sendForInspection(); break;
        case 8: inspectNext(); break;
        case 9: showFront(); break;
        case 10: displayQueue(); break;
        case 11: displayRecords(); break;
        case 12: showRecordsOf(); break;
        case 13: removeRecord(); break;
        case 14: displayStack(); break;
        case 15: showLatest(); break;
        case 16: undoInspection(); break;
        case 17: sortRecords(); break;
        case 18: searchByCondition(); break;
        case 19: showSummary(); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Invalid choice. Enter a number from 0 to 19.\n";
        }
    } while (choice != 0 && !inputEnded);

    if (inputEnded)
        cout << "\nInput ended. Exiting program.\n";
    deleteTree(root);
    deleteList();
    return 0;
}
