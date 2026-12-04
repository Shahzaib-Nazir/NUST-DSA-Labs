/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 8 task 4 - searching in a bst

what this program does:
- recursive and iterative search, both return the node address or nullptr
- searches for 40, 10, 70 and 25 in the tree from task 1
- also searches an empty tree

how search works:
compare the key with the current node.
- same value -> found it
- key is smaller -> go left
- key is bigger -> go right
- reached nullptr -> the key is not in the tree

nodes compared when searching for 25:
40 (25 is smaller, go left), 20 (25 is bigger, go right), 30 (25 is smaller, go left),
then left of 30 is nullptr so 25 is not found. that is 3 nodes compared.

time is o(h), one path from the root down.
*/

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// makes a new node with no children
Node* createNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}

Node* searchRecursive(Node* root, int key) {
    if (root == nullptr) {
        return nullptr;                         // ran out of tree, not found
    }
    if (root->data == key) {
        return root;                            // found it
    }
    if (key < root->data) {
        return searchRecursive(root->left, key);
    }
    return searchRecursive(root->right, key);
}

Node* searchIterative(Node* root, int key) {
    Node* cur = root;
    while (cur != nullptr) {
        if (cur->data == key) {
            return cur;                         // found it
        }
        if (key < cur->data) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return nullptr;                             // not found
}

// prints the nodes that get compared on the way
void showComparedNodes(Node* root, int key) {
    Node* cur = root;
    cout << "nodes compared for " << key << ": ";
    while (cur != nullptr) {
        cout << cur->data << " ";
        if (cur->data == key) {
            break;
        }
        if (key < cur->data) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    cout << endl;
}

// deletes all the nodes
void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    // same bst as task 1
    Node* root = createNode(40);
    root->left = createNode(20);
    root->right = createNode(60);
    root->left->left = createNode(10);
    root->left->right = createNode(30);
    root->right->left = createNode(50);
    root->right->right = createNode(70);

    int keys[4] = {40, 10, 70, 25};

    for (int i = 0; i < 4; i++) {
        int key = keys[i];

        Node* r = searchRecursive(root, key);
        if (r != nullptr) {
            cout << "recursive: " << key << " Found" << endl;
        } else {
            cout << "recursive: " << key << " Not found" << endl;
        }

        Node* it = searchIterative(root, key);
        if (it != nullptr) {
            cout << "iterative: " << key << " Found" << endl;
        } else {
            cout << "iterative: " << key << " Not found" << endl;
        }
    }

    cout << endl;
    showComparedNodes(root, 25);

    // empty tree
    cout << endl << "empty tree:" << endl;
    if (searchRecursive(nullptr, 40) != nullptr) {
        cout << "recursive: Found" << endl;
    } else {
        cout << "recursive: Not found" << endl;
    }
    if (searchIterative(nullptr, 40) != nullptr) {
        cout << "iterative: Found" << endl;
    } else {
        cout << "iterative: Not found" << endl;
    }

    freeTree(root);
    return 0;
}
