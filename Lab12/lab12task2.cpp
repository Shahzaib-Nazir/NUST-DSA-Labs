/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 12 task 2 - selection sort revision

what this program does:
- selection sort with a pass by pass print
- counts comparisons and real swaps
- uses {6, 2, 4, 5, 1} and {1, 2, 4, 5, 6}, each time on a fresh copy
- then tests all the inputs from the lab

how selection sort works:
- the array is split into a sorted part (left) and an unsorted part (right)
- each pass looks through the unsorted part to find the smallest number
- that number is put at the next position of the sorted part
- the swap only happens when the smallest is at a different index,
  if it is already in place there is nothing to swap

notes:
- comparisons are always n(n - 1) / 2, even for sorted input (10 for n = 5)
- swaps are at most n - 1, and sorted input needs 0 swaps
*/

#include <iostream>
using namespace std;

int comparisons = 0;        // counts value comparisons only
int swaps = 0;              // counts real swaps only
bool showSteps = false;     // turn on to print each pass

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;                   // smallest so far
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        // swap only if the smallest is somewhere else
        if (minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            swaps++;
        }

        if (showSteps) {
            cout << "  pass " << i + 1 << ": ";
            printArray(arr, n);
        }
    }
}

// true if the array is in ascending order
bool isSorted(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}

// true if both arrays have the same values with the same counts
bool sameValues(int a[], int b[], int n) {
    for (int i = 0; i < n; i++) {
        int countA = 0;
        int countB = 0;
        for (int j = 0; j < n; j++) {
            if (a[j] == a[i]) {
                countA++;
            }
            if (b[j] == a[i]) {
                countB++;
            }
        }
        if (countA != countB) {
            return false;
        }
    }
    return true;
}

// runs selection sort on a fresh copy and shows the counts
void demo(const char* name, int data[], int n) {
    int arr[10];
    for (int i = 0; i < n; i++) {
        arr[i] = data[i];
    }

    cout << "input (" << name << "): ";
    printArray(data, n);

    comparisons = 0;
    swaps = 0;
    selectionSort(arr, n);
    cout << "  comparisons: " << comparisons << ", swaps: " << swaps << endl;
    cout << endl;
}

// tests selection sort on a fresh copy of the data
void runTest(const char* name, int data[], int n) {
    int* arr = new int[n + 1];      // n + 1 so it is still allocated when n is 0
    for (int i = 0; i < n; i++) {
        arr[i] = data[i];
    }

    comparisons = 0;
    swaps = 0;
    selectionSort(arr, n);

    cout << name << ": ";
    if (isSorted(arr, n) && sameValues(data, arr, n)) {
        cout << "sorted ok";
    } else {
        cout << "WRONG RESULT";
    }
    cout << ", comparisons " << comparisons << ", swaps " << swaps << endl;

    delete[] arr;
}

int main() {
    int mixed[5] = {6, 2, 4, 5, 1};
    int sortedArr[5] = {1, 2, 4, 5, 6};
    int reverse[5] = {6, 5, 4, 2, 1};
    int repeated[5] = {4, -1, 4, 2, -1};
    int single[1] = {7};
    int empty[1] = {0};             // only here so the array exists, n will be 0

    cout << "=== step by step ===" << endl;
    showSteps = true;
    demo("mixed", mixed, 5);
    demo("sorted", sortedArr, 5);
    showSteps = false;

    cout << "=== tests ===" << endl;
    runTest("mixed order", mixed, 5);
    runTest("already sorted", sortedArr, 5);
    runTest("reverse sorted", reverse, 5);
    runTest("repeated and negative", repeated, 5);
    runTest("single element", single, 1);
    runTest("empty (n = 0)", empty, 0);

    return 0;
}
