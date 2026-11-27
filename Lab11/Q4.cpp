// name: Muhammad Shahzaib Nazir
// reg no: 543983
// section: D
//
// bubbleSort does n - 1 passes. in each pass it compares neighbours and swaps
// them if the left one is bigger, so the biggest of the unsorted part goes to
// the end. the unsorted part gets one smaller after every pass.
//
// bubbleSortOptimized is the same but has a swapped flag. if a whole pass
// makes no swaps the array is already sorted so it stops.
//
// why one pass on sorted input: the first pass finds no swaps, the flag stays
// false so we stop right there. the normal version still does all n - 1 passes.
//
// the counters are global so the sort functions can keep the given signatures.
// only comparisons between array elements are counted.

#include <iostream>
using namespace std;

int comparisons = 0;
int swaps = 0;

void swapInt(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

void printArray(int arr[], int n) {
    if (n == 0) {
        cout << "(empty)";
    }
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swapInt(arr[j], arr[j + 1]);
                swaps++;
            }
        }
        cout << "  pass " << pass + 1 << ": ";
        printArray(arr, n);
    }
}

void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swapInt(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        cout << "  pass " << pass + 1 << ": ";
        printArray(arr, n);

        if (!swapped) {
            cout << "  no swaps in this pass, stopping early" << endl;
            break;
        }
    }
}

// runs both versions on fresh copies of the same data
void runTest(string name, int data[], int n) {
    int copy[20];

    cout << "==== " << name << " ====" << endl;
    cout << "input: ";
    printArray(data, n);

    for (int i = 0; i < n; i++)
        copy[i] = data[i];
    comparisons = 0;
    swaps = 0;
    cout << "normal bubble sort:" << endl;
    bubbleSort(copy, n);
    cout << "  result: ";
    printArray(copy, n);
    cout << "  comparisons = " << comparisons << ", swaps = " << swaps << endl;

    for (int i = 0; i < n; i++)
        copy[i] = data[i];
    comparisons = 0;
    swaps = 0;
    cout << "optimized bubble sort:" << endl;
    bubbleSortOptimized(copy, n);
    cout << "  result: ";
    printArray(copy, n);
    cout << "  comparisons = " << comparisons << ", swaps = " << swaps << endl;
    cout << endl;
}

int main() {
    int a[] = {5, 1, 4, 2, 8};
    runTest("array 1", a, 5);

    int b[] = {1, 2, 4, 5, 8};
    runTest("already sorted", b, 5);

    int c[] = {8, 5, 4, 2, 1};
    runTest("reverse sorted", c, 5);

    int d[] = {3, 1, 3, 2, 1, 3};
    runTest("repeated values", d, 6);

    int e[1];
    runTest("n = 0", e, 0);

    int f[] = {7};
    runTest("n = 1", f, 1);

    return 0;
}
