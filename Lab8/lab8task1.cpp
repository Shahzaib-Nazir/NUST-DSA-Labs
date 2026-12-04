/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 8 task 1 - recursive depth first traversals

what this program does:
- builds the 7 node tree by linking nodes with the create node helper
- prints inorder, preorder and postorder on separate lines
- tests an empty tree (nullptr) and a single node tree

how the traversals work:
- inorder   = left, root, right
- preorder  = root, left, right
- postorder = left, right, root
- every function stops when the pointer is nullptr, that is the base case

my prediction before running:
inorder   : 10 20 30 40 50 60 70
preorder  : 40 20 10 30 60 50 70
postorder : 10 30 20 50 70 60 40

time is o(n) because every node is visited once.
extra space is o(h) because of the recursion, h is the height of the tree.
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

void inorder(Node* root) {
    if (root == nullptr) {
        return;                     // nothing here, go back
    }
    inorder(root->left);            // left first
    cout << root->data << " ";      // then the node
    inorder(root->right);           // then right
}

void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->data << " ";      // node first
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";      // node last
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

// prints all three traversals with labels
void printAll(Node* root) {
    cout << "inorder   : ";
    inorder(root);
    cout << endl;

    cout << "preorder  : ";
    preorder(root);
    cout << endl;

    cout << "postorder : ";
    postorder(root);
    cout << endl;
}

int main() {
    // build the tree by linking nodes
    Node* root = createNode(40);
    root->left = createNode(20);
    root->right = createNode(60);
    root->left->left = createNode(10);
    root->left->right = createNode(30);
    root->right->left = createNode(50);
    root->right->right = createNode(70);

    cout << "--- main tree ---" << endl;
    printAll(root);

    // empty tree test
    cout << endl << "--- empty tree ---" << endl;
    printAll(nullptr);
    cout << "(nothing printed, that is right for an empty tree)" << endl;

    // single node test
    cout << endl << "--- single node tree ---" << endl;
    Node* single = createNode(99);
    printAll(single);

    freeTree(root);
    freeTree(single);
    return 0;
}
