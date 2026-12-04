/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 12 task 4 - quick sort with lomuto partitioning

what this program does:
- partition (lomuto, last element is the pivot) and recursive quick sort
- traces the first partition of {6, 2, 4, 5, 3} showing low, high, pivot, i and j
- after every partition prints the array, pivot value, pivot index and the two ranges
- the pivot is shown in [brackets], it is in its final place and is never touched again
- counts comparisons of arr[j] with the pivot
- tests {1,2,3,4,5}, {5,4,3,2,1}, {3,3,3,3,3} and all the inputs from the lab

how partition works:
1. pivot = arr[high], i = low - 1
2. j goes from low to high - 1, if arr[j] <= pivot then i goes up and arr[i], arr[j] swap
3. at the end swap arr[i + 1] with arr[high], the pivot is now at i + 1
everything left of the pivot is <= pivot and everything right of it is > pivot.

how quick sort works:
- only partition when low < high, otherwise return (this covers n = 0 with high = -1,
  and one element ranges, and nothing gets accessed)
- p is the pivot index, then sort low to p - 1 and p + 1 to high

why one side can be empty and the other n - 1:
if the pivot is the smallest or biggest in the range (sorted, reverse sorted)
or all values are equal (everything is <= pivot), the pivot ends at one end.
so one side has 0 elements and the other has n - 1.
the ranges still get smaller because the pivot is left out, so every range is
at least 1 element shorter than the one before. that is why the recursion ends.

viva answers:
- does one partition sort the whole array? no, it only puts the pivot in its final
  place and splits the rest into smaller and bigger. the two sides still need sorting.
- why leave the pivot out of both calls? it is already in its final position.
  if we included it, a range could stay the same size and recurse forever.
- why can it be o(n^2)? with this pivot rule sorted or reverse input gives n - 1 and 0 splits
  every time, so the work is (n - 1) + (n - 2) + ... + 1 = n(n - 1) / 2 comparisons.

comparison of the algorithms (best / worst time, stable, extra space):
- bubble (normal)  : n^2 / n^2, stable, o(1)
- bubble optimized : n / n^2, stable, o(1)
- selection        : n^2 / n^2, not stable, o(1)
- insertion        : n / n^2, stable, o(1)
- quick (this one) : n log n / n^2, not stable, o(log n) stack on average, o(n) stack worst case
which ones like sorted input: insertion sort and optimized bubble sort get fast (about n).
normal bubble and selection do the same work no matter what.
quick sort with the last element pivot actually gets worse on sorted input.
swaps and insertion sort shifts are kept as separate counts, they are not the same thing.
*/

#include <iostream>
using namespace std;

int comparisons = 0;        // counts arr[j] with pivot comparisons only
bool showSteps = false;     // turn on to print the trace
int partitionCalls = 0;     // used to trace only the first partition
int arrSize = 0;            // full size, only used for printing

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// prints the array with the pivot in brackets
void printMarked(int arr[], int n, int pivotIndex) {
    for (int i = 0; i < n; i++) {
        if (i == pivotIndex) {
            cout << "[" << arr[i] << "] ";
        } else {
            cout << arr[i] << " ";
        }
    }
    cout << endl;
}

// prints a range, or says it is empty
void printRange(int low, int high) {
    if (low > high) {
        cout << "(empty)" << endl;
    } else {
        cout << low << " to " << high << endl;
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    // only trace the very first partition call
    bool trace = showSteps && (partitionCalls == 0);
    partitionCalls++;

    if (trace) {
        cout << "first partition: low = " << low << ", high = " << high
             << ", pivot = " << pivot << ", i = " << i << endl;
    }

    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            if (trace) {
                cout << "  j = " << j << ": " << arr[i] << " <= " << pivot
                     << ", i becomes " << i << ", swap arr[" << i << "] and arr[" << j << "]: ";
                printArray(arr, arrSize);
            }
        } else {
            if (trace) {
                cout << "  j = " << j << ": " << arr[j] << " > " << pivot
                     << ", skip, i stays " << i << ": ";
                printArray(arr, arrSize);
            }
        }
    }

    // put the pivot between the small and big parts
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    if (trace) {
        cout << "  swap arr[" << i + 1 << "] and arr[" << high << "] (pivot goes in): ";
        printArray(arr, arrSize);
    }

    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);

        if (showSteps) {
            cout << "partition on range " << low << " to " << high
                 << ", pivot value " << arr[p] << ", pivot index " << p << endl;
            cout << "  array: ";
            printMarked(arr, arrSize, p);
            cout << "  left range : ";
            printRange(low, p - 1);
            cout << "  right range: ";
            printRange(p + 1, high);
        }

        quickSort(arr, low, p - 1);         // left of the pivot
        quickSort(arr, p + 1, high);        // right of the pivot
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

// tests quick sort on a fresh copy of the data
void runTest(const char* name, int data[], int n) {
    int* arr = new int[n + 1];      // n + 1 so it is still allocated when n is 0
    for (int i = 0; i < n; i++) {
        arr[i] = data[i];
    }

    comparisons = 0;
    arrSize = n;
    quickSort(arr, 0, n - 1);       // for n = 0 this is low = 0, high = -1

    cout << name << ": ";
    if (isSorted(arr, n) && sameValues(data, arr, n)) {
        cout << "sorted ok";
    } else {
        cout << "WRONG RESULT";
    }
    cout << ", comparisons " << comparisons << endl;

    delete[] arr;
}

int main() {
    int lab[5] = {6, 2, 4, 5, 3};
    int sortedArr[5] = {1, 2, 3, 4, 5};
    int reverse[5] = {5, 4, 3, 2, 1};
    int same[5] = {3, 3, 3, 3, 3};
    int mixed[5] = {6, 2, 4, 5, 1};
    int sortedLab[5] = {1, 2, 4, 5, 6};
    int reverseLab[5] = {6, 5, 4, 2, 1};
    int repeated[5] = {4, -1, 4, 2, -1};
    int single[1] = {7};
    int empty[1] = {0};             // only here so the array exists, n will be 0

    // full trace on the lab array
    cout << "=== trace on {6, 2, 4, 5, 3} ===" << endl;
    int arr[5];
    for (int i = 0; i < 5; i++) {
        arr[i] = lab[i];
    }
    showSteps = true;
    partitionCalls = 0;
    comparisons = 0;
    arrSize = 5;
    quickSort(arr, 0, 4);
    showSteps = false;
    cout << "final: ";
    printArray(arr, 5);
    cout << "comparisons: " << comparisons << endl;
    cout << endl;

    cout << "=== bad pivot cases ===" << endl;
    runTest("sorted 1 2 3 4 5", sortedArr, 5);
    runTest("reverse 5 4 3 2 1", reverse, 5);
    runTest("all same 3 3 3 3 3", same, 5);
    cout << endl;

    cout << "=== tests ===" << endl;
    runTest("mixed order", mixed, 5);
    runTest("already sorted", sortedLab, 5);
    runTest("reverse sorted", reverseLab, 5);
    runTest("repeated and negative", repeated, 5);
    runTest("single element", single, 1);
    runTest("empty (n = 0)", empty, 0);

    return 0;
}
