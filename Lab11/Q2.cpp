// name: Muhammad Shahzaib Nazir
// reg no: 543983
// section: D
//
// steps: build a max heap once, then repeat this. swap the root (the biggest)
// with the last element of the active heap, shrink the active heap by one and
// call maxHeapify on index 0. the "|" in the output splits the active heap
// (left) from the sorted part (right).
//
// first two iterations on 35 12 43 8 51 27 19:
// build heap:  51 35 43 8 12 27 19
// iter 1: swap 51 and 19 -> 19 35 43 8 12 27 | 51, heapify -> 43 35 27 8 12 19 | 51
// iter 2: swap 43 and 19 -> 19 35 27 8 12 | 43 51, heapify -> 35 19 27 8 12 | 43 51
//
// why ascending: the root of a max heap is the biggest, we keep dropping it at
// the back of the array so the biggest ends up last, then the next biggest etc.
//
// why no buildMaxHeap after each swap: after the swap only the root is wrong,
// both subtrees are still heaps, so one maxHeapify on the root is enough.
//
// why build is O(n): most nodes are near the bottom and sink very little. the
// sum of the work over all levels adds up to about 2n, so it is O(n).
// heap sort is O(n log n) worst case because we do n heapify calls and each
// one costs at most log n.

#include <iostream>
using namespace std;

void swapInt(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

void maxHeapify(int arr[], int n, int i) {
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && arr[left] > arr[largest])
            largest = left;
        if (right < n && arr[right] > arr[largest])
            largest = right;

        if (largest == i)
            break;

        swapInt(arr[i], arr[largest]);
        i = largest;
    }
}

void buildMaxHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        maxHeapify(arr, n, i);
    }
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

// prints the array with a | between heap part and sorted part
void printWithBoundary(int arr[], int n, int heapSize) {
    for (int i = 0; i < n; i++) {
        if (i == heapSize)
            cout << "| ";
        cout << arr[i] << " ";
    }
    cout << endl;
}

void heapSort(int arr[], int n) {
    buildMaxHeap(arr, n);
    cout << "  after build: ";
    printWithBoundary(arr, n, n);

    int heapSize = n;
    for (int last = n - 1; last > 0; last--) {
        swapInt(arr[0], arr[last]);
        heapSize--;
        maxHeapify(arr, heapSize, 0);

        cout << "  swap with index " << last << ": ";
        printWithBoundary(arr, n, heapSize);
    }
}

bool isSorted(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i])
            return false;
    }
    return true;
}

void runTest(string name, int arr[], int n) {
    cout << "---- " << name << " ----" << endl;
    cout << "before: ";
    printArray(arr, n);

    heapSort(arr, n);

    cout << "after:  ";
    printArray(arr, n);
    if (isSorted(arr, n))
        cout << "sorted ok" << endl;
    else
        cout << "NOT sorted" << endl;
    cout << endl;
}

int main() {
    int a[] = {35, 12, 43, 8, 51, 27, 19};
    runTest("given array", a, 7);

    int sorted[] = {1, 2, 3, 4, 5, 6};
    runTest("already sorted", sorted, 6);

    int reverse[] = {9, 8, 7, 6, 5, 4};
    runTest("reverse sorted", reverse, 6);

    int repeated[] = {4, 2, 4, 1, 2, 4, 1};
    runTest("repeated values", repeated, 7);

    int empty[1];
    runTest("n = 0", empty, 0);

    int single[] = {10};
    runTest("n = 1", single, 1);

    return 0;
}
