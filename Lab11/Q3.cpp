// name: Muhammad Shahzaib Nazir
// reg no: 543983
// section: D
//
// the jobs are kept in an array of 20. bigger priority number = served first.
// insertJob puts the job at the end and moves it up while it is bigger than
// its parent. removeJob takes the root, puts the last job in the root spot,
// shrinks the size and moves it down (same idea as maxHeapify).
// peekJob only copies the root out and does not touch the queue.
// whole Job records are swapped so the id always stays with its priority.
//
// display shows heap array order, this is NOT the service order.
//
// time: insert is O(log n) worst case, remove is O(log n) worst case,
// peek is O(1).
//
// difference from a fifo queue: a fifo queue serves whoever came first.
// here the job with the highest priority goes first no matter when it came.

#include <iostream>
using namespace std;

const int CAPACITY = 20;

struct Job {
    int id;
    int priority;
};

void swapJob(Job &a, Job &b) {
    Job temp = a;
    a = b;
    b = temp;
}

bool insertJob(Job heap[], int &size, int capacity, Job item) {
    if (size == capacity)
        return false;

    heap[size] = item;
    int i = size;
    size++;

    while (i > 0) {
        int parent = (i - 1) / 2;
        if (heap[i].priority > heap[parent].priority) {
            swapJob(heap[i], heap[parent]);
            i = parent;
        } else {
            break;
        }
    }
    return true;
}

bool peekJob(const Job heap[], int size, Job &item) {
    if (size == 0)
        return false;
    item = heap[0];
    return true;
}

bool removeJob(Job heap[], int &size, Job &item) {
    if (size == 0)
        return false;

    item = heap[0];
    heap[0] = heap[size - 1];
    size--;

    int i = 0;
    while (true) {
        int largest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < size && heap[left].priority > heap[largest].priority)
            largest = left;
        if (right < size && heap[right].priority > heap[largest].priority)
            largest = right;

        if (largest == i)
            break;

        swapJob(heap[i], heap[largest]);
        i = largest;
    }
    return true;
}

void displayJobs(Job heap[], int size) {
    cout << "queue in heap order (not service order), size = " << size << endl;
    if (size == 0) {
        cout << "  (empty)" << endl;
    }
    for (int i = 0; i < size; i++) {
        cout << "  [" << i << "] id " << heap[i].id
             << ", priority " << heap[i].priority << endl;
    }
}

void doInsert(Job heap[], int &size, int id, int priority) {
    Job j;
    j.id = id;
    j.priority = priority;
    if (insertJob(heap, size, CAPACITY, j))
        cout << "inserted job " << id << " (priority " << priority << ")" << endl;
    else
        cout << "queue is full, could not insert job " << id << endl;
}

void doPeek(Job heap[], int size) {
    Job j;
    if (peekJob(heap, size, j))
        cout << "next job: id " << j.id << ", priority " << j.priority
             << " (size still " << size << ")" << endl;
    else
        cout << "queue is empty, nothing to peek" << endl;
}

void doRemove(Job heap[], int &size) {
    Job j;
    if (removeJob(heap, size, j))
        cout << "removed job: id " << j.id << ", priority " << j.priority
             << " (size now " << size << ")" << endl;
    else
        cout << "queue is empty, nothing to remove" << endl;
}

void runTestSequence() {
    Job heap[CAPACITY];
    int size = 0;

    cout << "=== test sequence ===" << endl;
    cout << "empty queue checks:" << endl;
    doPeek(heap, size);
    doRemove(heap, size);

    doInsert(heap, size, 101, 3);
    doInsert(heap, size, 102, 5);
    doInsert(heap, size, 103, 1);
    doInsert(heap, size, 104, 4);
    displayJobs(heap, size);

    int before = size;
    doPeek(heap, size);
    if (before == size)
        cout << "peek did not change the size" << endl;

    doRemove(heap, size);
    doInsert(heap, size, 105, 6);
    displayJobs(heap, size);

    cout << "removing everything left:" << endl;
    while (size > 0) {
        doRemove(heap, size);
    }
    doRemove(heap, size);

    cout << "full queue check:" << endl;
    for (int i = 0; i < CAPACITY; i++) {
        Job j;
        j.id = 200 + i;
        j.priority = 10 + i;
        insertJob(heap, size, CAPACITY, j);
    }
    cout << "filled with " << size << " jobs" << endl;
    doInsert(heap, size, 999, 500);
    cout << "size is still " << size << endl;
    cout << "=== end of test sequence ===" << endl;
}

int main() {
    Job heap[CAPACITY];
    int size = 0;
    int choice = 0;

    while (choice != 5) {
        cout << endl;
        cout << "1. insert job" << endl;
        cout << "2. peek" << endl;
        cout << "3. remove" << endl;
        cout << "4. display" << endl;
        cout << "5. exit" << endl;
        cout << "6. run test sequence" << endl;
        cout << "choice: ";
        if (!(cin >> choice)) {
            break;
        }

        if (choice == 1) {
            int id, priority;
            cout << "job id: ";
            cin >> id;
            cout << "priority: ";
            cin >> priority;
            doInsert(heap, size, id, priority);
        } else if (choice == 2) {
            doPeek(heap, size);
        } else if (choice == 3) {
            doRemove(heap, size);
        } else if (choice == 4) {
            displayJobs(heap, size);
        } else if (choice == 6) {
            runTestSequence();
        } else if (choice != 5) {
            cout << "not a valid option" << endl;
        }
    }

    cout << "bye" << endl;
    return 0;
}
