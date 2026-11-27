// name: Muhammad Shahzaib Nazir
// reg no: 543983
// section: D
//
// tree before heap (35 12 43 8 51 27 19):
//   35 has children 12 and 43
//   12 has children 8 and 51
//   43 has children 27 and 19
// tree after heap (51 35 43 8 12 27 19):
//   51 has children 35 and 43
//   35 has children 8 and 12
//   43 has children 27 and 19

#include <iostream>
using namespace std;

// swap two integers
void swapInt(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// maxHeapify fixes one node. it looks at the node and its two children,
// finds the biggest one and if the biggest is a child it swaps and keeps
// going down. i used a loop instead of recursion so no extra space is used.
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

// buildMaxHeap calls maxHeapify on every non leaf node, starting from
// n/2 - 1 and going back to 0. children of i are 2i+1 and 2i+2.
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

// prints the tree level by level
void printTree(int arr[], int n) {
    if (n == 0) {
        cout << "  (empty tree)" << endl;
        return;
    }
    int levelStart = 0;
    int levelSize = 1;
    int level = 0;
    while (levelStart < n) {
        cout << "  level " << level << ": ";
        for (int i = levelStart; i < levelStart + levelSize && i < n; i++) {
            cout << arr[i] << "  ";
        }
        cout << endl;
        levelStart = levelStart + levelSize;
        levelSize = levelSize * 2;
        level++;
    }
}

// checks every non leaf node against its children
bool checkHeap(int arr[], int n) {
    bool ok = true;
    for (int i = 0; i < n / 2; i++) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        cout << "  node " << arr[i] << " (index " << i << "): ";
        if (left < n) {
            cout << "left " << arr[left];
            if (arr[i] < arr[left]) {
                cout << " BAD";
                ok = false;
            } else {
                cout << " ok";
            }
        }
        if (right < n) {
            cout << ", right " << arr[right];
            if (arr[i] < arr[right]) {
                cout << " BAD";
                ok = false;
            } else {
                cout << " ok";
            }
        }
        cout << endl;
    }
    if (n < 2) {
        cout << "  no non leaf nodes to check" << endl;
    }
    return ok;
}

void runTest(string name, int arr[], int n) {
    cout << "---- " << name << " ----" << endl;
    cout << "before: ";
    printArray(arr, n);
    printTree(arr, n);

    buildMaxHeap(arr, n);

    cout << "after:  ";
    printArray(arr, n);
    printTree(arr, n);

    if (checkHeap(arr, n))
        cout << "heap property holds" << endl;
    else
        cout << "heap property broken" << endl;
    cout << endl;
}

int main() {
    int a[] = {35, 12, 43, 8, 51, 27, 19};
    runTest("given array", a, 7);

    int empty[1];
    runTest("empty array", empty, 0);

    int single[] = {42};
    runTest("single element", single, 1);

    int repeated[] = {7, 7, 3, 7, 3, 3, 7, 7};
    runTest("repeated values", repeated, 8);

    return 0;
}
