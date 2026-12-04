/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 12 task 3 - insertion sort

what this program does:
- insertion sort using a key variable and shifts (not swaps)
- prints the array after each key is inserted
- counts comparisons and right shifts separately
- tests sorted, reverse sorted, nearly sorted and the other inputs from the lab

how insertion sort works:
- the left part of the array (the prefix) is always sorted, it starts as just index 0
- start at index 1, save that element as the key
- look at the prefix from right to left (j starts at i - 1)
- while arr[j] is bigger than the key, copy it one place to the right (a shift)
- when we stop, the gap is at j + 1, so put the key there
- j >= 0 is checked first so we never read arr[-1]

hand trace of {6, 2, 4, 5, 1}:
i = 1, key = 2, shifted 6            -> 2 6 4 5 1
i = 2, key = 4, shifted 6             -> 2 4 6 5 1
i = 3, key = 5, shifted 6            -> 2 4 5 6 1
i = 4, key = 1, shifted 6 5 4 2       -> 1 2 4 5 6 
that is 9 comparisons and 7 shifts. the program output should match this.
(a comparison is counted every time arr[j] is checked against the key,
 including the one that fails and stops the loop)

why sorted input needs no shifts:
the first comparison at every key fails (the left neighbour is not bigger),
so the loop stops right away. it only does n - 1 comparisons.

why it works well on nearly sorted input:
most keys are already in the right place and stop after one comparison.
only the few out of place ones need shifting, so the work is close to n.

why arr[j] > key and not arr[j] >= key:
with > we stop as soon as we meet an equal value, so the key lands after it.
equal values never jump over each other, so their original order stays (it is stable).
with >= the key would be shifted in front of equal values and the order would change.
*/

#include <iostream>
using namespace std;

int comparisons = 0;        // counts value comparisons only
int shifts = 0;             // counts right shifts only
bool showSteps = false;     // turn on to print each insertion

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];                   // the element we want to place
        int j = i - 1;
        int shiftedNow = 0;

        while (j >= 0) {                    // check j first
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];        // shift right
                shifts++;
                shiftedNow++;
                j--;
            } else {
                break;                      // found the spot
            }
        }

        arr[j + 1] = key;                   // put the key in the gap

        if (showSteps) {
            cout << "  key " << key << ", shifted " << shiftedNow << ": ";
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

// tests insertion sort on a fresh copy of the data
void runTest(const char* name, int data[], int n) {
    int* arr = new int[n + 1];      // n + 1 so it is still allocated when n is 0
    for (int i = 0; i < n; i++) {
        arr[i] = data[i];
    }

    comparisons = 0;
    shifts = 0;
    insertionSort(arr, n);

    cout << name << ": ";
    if (isSorted(arr, n) && sameValues(data, arr, n)) {
        cout << "sorted ok";
    } else {
        cout << "WRONG RESULT";
    }
    cout << ", comparisons " << comparisons << ", shifts " << shifts << endl;

    delete[] arr;
}

int main() {
    int mixed[5] = {6, 2, 4, 5, 1};
    int sortedArr[5] = {1, 2, 4, 5, 6};
    int reverse[5] = {6, 5, 4, 2, 1};
    int nearly[5] = {1, 2, 4, 3, 5};
    int repeated[5] = {4, -1, 4, 2, -1};
    int single[1] = {7};
    int empty[1] = {0};             // only here so the array exists, n will be 0

    // step by step on the lab array
    cout << "=== step by step ===" << endl;
    cout << "input: ";
    printArray(mixed, 5);
    int arr[5];
    for (int i = 0; i < 5; i++) {
        arr[i] = mixed[i];
    }
    showSteps = true;
    comparisons = 0;
    shifts = 0;
    insertionSort(arr, 5);
    showSteps = false;
    cout << "  comparisons: " << comparisons << ", shifts: " << shifts << endl;
    cout << endl;

    cout << "=== tests ===" << endl;
    runTest("mixed order", mixed, 5);
    runTest("already sorted", sortedArr, 5);
    runTest("reverse sorted", reverse, 5);
    runTest("nearly sorted", nearly, 5);
    runTest("repeated and negative", repeated, 5);
    runTest("single element", single, 1);
    runTest("empty (n = 0)", empty, 0);

    return 0;
}
