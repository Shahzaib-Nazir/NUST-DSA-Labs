/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 12 task 1 - bubble sort revision

what this program does:
- normal bubble sort, always does n - 1 passes
- optimized bubble sort, same thing but stops when a pass has no swaps
- prints the array after every pass for {6, 2, 4, 5, 1} and {1, 2, 4, 5, 6}
- counts comparisons and real swaps for both versions
- then tests both versions on all the test inputs from the lab

how bubble sort works:
- go through the array and compare each pair of neighbours
- swap them only if the left one is bigger than the right one
- after each pass the biggest unsorted number ends up at the end
- so the unsorted part gets shorter by one every pass (that is the j loop limit)

why the optimized version stops early:
if a whole pass finishes with no swaps, every pair was already in order,
so the array is sorted and more passes would only waste time.
on {1, 2, 4, 5, 6} the first pass has no swaps, so it stops after 1 pass
and 4 comparisons. the normal version still does 4 passes and 10 comparisons.

on {6, 2, 4, 5, 1} both versions need all 4 passes, because every pass has a swap.
so the counts come out the same for that one.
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

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {               // n - 1 passes
        for (int j = 0; j < n - 1 - i; j++) {       // unsorted part gets smaller
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }
        if (showSteps) {
            cout << "  pass " << i + 1 << ": ";
            printArray(arr, n);
        }
    }
}

void bubbleSortOptimized(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;                       // did this pass swap anything
        for (int j = 0; j < n - 1 - i; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                swapped = true;
            }
        }
        if (showSteps) {
            cout << "  pass " << i + 1 << ": ";
            printArray(arr, n);
        }
        if (!swapped) {
            if (showSteps) {
                cout << "  no swaps in this pass, stopping early" << endl;
            }
            break;                                  // already sorted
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

// runs both versions on a fresh copy and shows the counts
void demo(const char* name, int data[], int n) {
    int arr[10];

    cout << "input (" << name << "): ";
    printArray(data, n);

    // normal version
    for (int i = 0; i < n; i++) {
        arr[i] = data[i];
    }
    comparisons = 0;
    swaps = 0;
    cout << "normal bubble sort" << endl;
    bubbleSort(arr, n);
    cout << "  comparisons: " << comparisons << ", swaps: " << swaps << endl;

    // optimized version
    for (int i = 0; i < n; i++) {
        arr[i] = data[i];
    }
    comparisons = 0;
    swaps = 0;
    cout << "optimized bubble sort" << endl;
    bubbleSortOptimized(arr, n);
    cout << "  comparisons: " << comparisons << ", swaps: " << swaps << endl;
    cout << endl;
}

// tests one version on a fresh copy of the data
void runTest(const char* name, int data[], int n, bool optimized) {
    int* arr = new int[n + 1];      // n + 1 so it is still allocated when n is 0
    for (int i = 0; i < n; i++) {
        arr[i] = data[i];
    }

    comparisons = 0;
    swaps = 0;
    if (optimized) {
        bubbleSortOptimized(arr, n);
    } else {
        bubbleSort(arr, n);
    }

    cout << name;
    if (optimized) {
        cout << " (optimized): ";
    } else {
        cout << " (normal): ";
    }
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
    for (int v = 0; v < 2; v++) {
        bool optimized = (v == 1);
        runTest("mixed order", mixed, 5, optimized);
        runTest("already sorted", sortedArr, 5, optimized);
        runTest("reverse sorted", reverse, 5, optimized);
        runTest("repeated and negative", repeated, 5, optimized);
        runTest("single element", single, 1, optimized);
        runTest("empty (n = 0)", empty, 0, optimized);
        cout << endl;
    }

    return 0;
}
