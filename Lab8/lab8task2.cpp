/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 8 task 2 - level order traversal using a queue

what this program does:
- prints the tree level by level, left to right
- uses a queue so nodes come out in the same order they went in

how it works:
1. if the tree is empty, just return
2. put the root in the queue
3. take a node out of the queue and print it
4. put its left child in (if it has one), then its right child
5. repeat from step 3 until the queue is empty

expected output for the main tree: 40 20 60 10 30 50 70

time is o(n), every node goes in and out of the queue once.
extra space is o(w), w is the most nodes on any one level.
*/

#include <iostream>
#include <queue>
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

void levelOrder(Node* root) {
    if (root == nullptr) {
        return;                         // empty tree, nothing to do
    }

    queue<Node*> q;
    q.push(root);                       // start with the root

    while (!q.empty()) {
        Node* cur = q.front();          // oldest node in the queue
        q.pop();
        cout << cur->data << " ";

        if (cur->left != nullptr) {
            q.push(cur->left);          // left goes in first
        }
        if (cur->right != nullptr) {
            q.push(cur->right);
        }
    }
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
    // build the tree
    Node* root = createNode(40);
    root->left = createNode(20);
    root->right = createNode(60);
    root->left->left = createNode(10);
    root->left->right = createNode(30);
    root->right->left = createNode(50);
    root->right->right = createNode(70);

    cout << "main tree    : ";
    levelOrder(root);
    cout << endl;

    // empty tree
    cout << "empty tree   : ";
    levelOrder(nullptr);
    cout << "(nothing printed)" << endl;

    // single node
    Node* single = createNode(99);
    cout << "single node  : ";
    levelOrder(single);
    cout << endl;

    freeTree(root);
    freeTree(single);
    return 0;
}
