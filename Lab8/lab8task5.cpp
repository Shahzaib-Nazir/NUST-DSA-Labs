/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 8 task 5 - recursive insertion in a bst

what this program does:
- recursive insert returns the root of the updated subtree
- starts from an empty tree and inserts 40, 20, 60, 10, 30, 50, 70
- then inserts 25, then tries to insert 20 again (duplicate)
- prints inorder after the last two so we can see it is sorted and has no duplicate
- searches for 25 to check it is in the tree

how insertion works:
- if the spot is nullptr, make the new node there (this also covers the empty tree)
- if the value is smaller than the node, insert into the left side
- if the value is bigger, insert into the right side
- if the value is the same, do nothing (duplicates are ignored)
- the returned pointer gets assigned back (root->left = ..., root->right = ...)
  so the new node gets linked to its parent

time is o(h). that is o(log n) for a balanced tree and o(n) for a skewed one.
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

Node* insertRecursive(Node* root, int value) {
    if (root == nullptr) {
        return createNode(value);               // found the empty spot
    }
    if (value < root->data) {
        root->left = insertRecursive(root->left, value);
    } else if (value > root->data) {
        root->right = insertRecursive(root->right, value);
    }
    // equal value: do nothing
    return root;
}

Node* searchRecursive(Node* root, int key) {
    if (root == nullptr) {
        return nullptr;
    }
    if (root->data == key) {
        return root;
    }
    if (key < root->data) {
        return searchRecursive(root->left, key);
    }
    return searchRecursive(root->right, key);
}

void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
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
    Node* root = nullptr;                       // start empty

    int values[7] = {40, 20, 60, 10, 30, 50, 70};
    for (int i = 0; i < 7; i++) {
        root = insertRecursive(root, values[i]);    // always assign it back
    }

    cout << "after the first 7 inserts : ";
    inorder(root);
    cout << endl;

    // insert 25
    root = insertRecursive(root, 25);
    cout << "after inserting 25        : ";
    inorder(root);
    cout << endl;

    // try 20 again
    root = insertRecursive(root, 20);
    cout << "after inserting 20 again  : ";
    inorder(root);
    cout << endl;

    // check 25 is there
    if (searchRecursive(root, 25) != nullptr) {
        cout << "25 Found" << endl;
    } else {
        cout << "25 Not found" << endl;
    }

    freeTree(root);
    return 0;
}
