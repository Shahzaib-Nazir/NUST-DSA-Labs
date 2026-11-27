// name: Muhammad Shahzaib Nazir
// reg no: 543983
// section: D
//
// why selection sort still scans sorted input: it has no way of knowing the
// rest is sorted until it has looked at all of it, so it always does
// n(n-1)/2 comparisons.
//
// why at most n - 1 swaps: each pass fixes one position with at most one swap
// and the last element needs no pass, so there are n - 1 passes max.
//
// comparison results (counts are printed by the table at the end)
//   input            bubble        bubble optimized    selection
//   5 1 4 2 8        10 cmp, 4 sw  9 cmp, 4 sw         10 cmp, 2 sw
//   1 2 4 5 8        10 cmp, 0 sw  4 cmp, 0 sw         10 cmp, 0 sw
//   8 5 4 2 1        10 cmp, 10 sw 10 cmp, 10 sw       10 cmp, 2 sw
//
// viva notes
// stability (equal keys keep their original order): bubble sort is stable
// because we only swap when left > right, never on equal. heap sort is not
// stable since the heap jumps elements over each other. selection sort (the
// swap version) is not stable either, e.g. 4a 4b 1 -> swapping 4a with 1 puts
// 4a after 4b.
// worst case time: heap sort O(n log n), bubble O(n^2), selection O(n^2).
// extra space of my heapify: O(1), it is a loop with a few variables. a
// recursive heapify would use O(log n) stack.

#include <iostream>
using namespace std;

int comparisons = 0;
int swaps = 0;
bool showPasses = true;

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
        if (!swapped)
            break;
    }
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }
        if (minIndex != i) {
            swapInt(arr[i], arr[minIndex]);
            swaps++;
        }
        if (showPasses) {
            cout << "  pass " << i + 1 << ": ";
            printArray(arr, n);
        }
    }
}

// selection sort with traces on one input
void runSelection(string name, int data[], int n) {
    int copy[20];
    for (int i = 0; i < n; i++)
        copy[i] = data[i];

    cout << "==== selection sort: " << name << " ====" << endl;
    cout << "input: ";
    printArray(data, n);

    comparisons = 0;
    swaps = 0;
    showPasses = true;
    selectionSort(copy, n);

    cout << "  result: ";
    printArray(copy, n);
    cout << "  comparisons = " << comparisons << ", swaps = " << swaps << endl;
    cout << endl;
}

// one row of the table, runs all three sorts on fresh copies
void tableRow(string name, int data[], int n) {
    int copy[20];
    int bc, bs, oc, os, sc, ss;

    showPasses = false;

    for (int i = 0; i < n; i++)
        copy[i] = data[i];
    comparisons = 0;
    swaps = 0;
    bubbleSort(copy, n);
    bc = comparisons;
    bs = swaps;

    for (int i = 0; i < n; i++)
        copy[i] = data[i];
    comparisons = 0;
    swaps = 0;
    bubbleSortOptimized(copy, n);
    oc = comparisons;
    os = swaps;

    for (int i = 0; i < n; i++)
        copy[i] = data[i];
    comparisons = 0;
    swaps = 0;
    selectionSort(copy, n);
    sc = comparisons;
    ss = swaps;

    cout << name << endl;
    cout << "   bubble:            " << bc << " comparisons, " << bs << " swaps" << endl;
    cout << "   bubble optimized:  " << oc << " comparisons, " << os << " swaps" << endl;
    cout << "   selection:         " << sc << " comparisons, " << ss << " swaps" << endl;
}

int main() {
    int a[] = {5, 1, 4, 2, 8};
    int b[] = {1, 2, 4, 5, 8};
    int c[] = {8, 5, 4, 2, 1};
    int d[] = {3, 1, 3, 2, 1, 3};
    int e[1];
    int f[] = {7};

    runSelection("array 1", a, 5);
    runSelection("already sorted", b, 5);
    runSelection("reverse sorted", c, 5);
    runSelection("repeated values", d, 6);
    runSelection("n = 0", e, 0);
    runSelection("n = 1", f, 1);

    cout << "==== comparison table ====" << endl;
    tableRow("5 1 4 2 8", a, 5);
    tableRow("1 2 4 5 8", b, 5);
    tableRow("8 5 4 2 1", c, 5);
    tableRow("3 1 3 2 1 3 (repeated)", d, 6);

    return 0;
}
