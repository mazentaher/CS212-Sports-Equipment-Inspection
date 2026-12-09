#pragma once
#include <iostream>
#include <string>
#include "conditions.h"
using namespace std;

// copies the record pointers from the list into an array
int listToArray(Record* arr[]) {
    int n = 0;
    for (Record* current = head; current != NULL; current = current->next) {
        arr[n] = current;
        n++;
    }
    return n;
}

// insertion sort by condition (A to Z: Damaged, Fair, Good)
// uses ">" so records with the same condition keep their inspection order
void insertionSort(Record* arr[], int n) {
    for (int i = 1; i < n; i++) {
        Record* key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j]->condition > key->condition) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// binary search for a condition on the sorted array; prints every step
int binarySearch(Record* arr[], int n, string condition) {
    int low = 0, high = n - 1, step = 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        cout << "  Step " << step << ": low=" << low << " high=" << high << " mid=" << mid
             << " (" << arr[mid]->condition << ")\n";
        step++;
        if (arr[mid]->condition == condition)
            return mid;
        if (arr[mid]->condition < condition)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// from one match, moves left to the first match and shows every match
int showAllMatches(Record* arr[], int n, int index, string condition) {
    while (index > 0 && arr[index - 1]->condition == condition)
        index--;
    int found = 0;
    while (index < n && arr[index]->condition == condition) {
        printRecord(arr[index]);
        found++;
        index++;
    }
    return found;
}
