// name: Muhammad Shahzaib Nazir
// registration no: 543983
// section: D

// lab 10 task 2: avl insertion and rotations

#include <iostream>
#include <string>
using namespace std;

// node structure
struct Node {
    int data;
    Node *left, *right;
    int height;
};

// create a new node
Node* newNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    n->height = 1;
    return n;
}

// get height of the tree
int height(Node* n) {
    if (n == nullptr)
        return 0;
    return n->height;
}

// get balance factor of a node
int getBalance(Node* n) {
    if (n == nullptr)
        return 0;
    return height(n->left) - height(n->right);
}

// update height of a node
void updateHeight(Node* n) {
    int l = height(n->left);
    int r = height(n->right);
    if (l > r)
        n->height = 1 + l;
    else
        n->height = 1 + r;
}

Node* rightRotate(Node* root) {
    Node* x = root->left;
    Node* t = x->right;

    x->right = root;
    root->left = t;

    // old root first, then the new one
    updateHeight(root);
    updateHeight(x);
    return x;
}

Node* leftRotate(Node* root) {
    Node* x = root->right;
    Node* t = x->left;

    x->left = root;
    root->right = t;

    updateHeight(root);
    updateHeight(x);
    return x;
}

Node* insertAVL(Node* root, int value) {
    if (root == nullptr)
        return newNode(value);

    if (value < root->data)
        root->left = insertAVL(root->left, value);
    else if (value > root->data)
        root->right = insertAVL(root->right, value);
    else
        return root;

    updateHeight(root);
    int bf = getBalance(root);

    if (bf > 1) {
        if (getBalance(root->left) >= 0) {
            cout << "  imbalance at " << root->data << ": ll case, right rotate" << endl;
            return rightRotate(root);
        }
        else {
            cout << "  imbalance at " << root->data << ": lr case, left rotate child then right rotate" << endl;
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }
    }
    if (bf < -1) {
        if (getBalance(root->right) <= 0) {
            cout << "  imbalance at " << root->data << ": rr case, left rotate" << endl;
            return leftRotate(root);
        }
        else {
            cout << "  imbalance at " << root->data << ": rl case, right rotate child then left rotate" << endl;
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }
    }
    return root;
}

void preorder(Node* root) {
    if (root == nullptr)
        return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (root == nullptr)
        return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// true if every node has balance factor -1, 0 or 1
bool isBalanced(Node* root) {
    if (root == nullptr)
        return true;
    int bf = getBalance(root);
    if (bf < -1 || bf > 1)
        return false;
    return isBalanced(root->left) && isBalanced(root->right);
}

void freeTree(Node* root) {
    if (root == nullptr)
        return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// inserts a list of keys into a fresh tree and prints the result
void runTest(string label, int keys[], int n) {
    Node* root = nullptr;
    cout << label << endl;

    for (int i = 0; i < n; i++)
        root = insertAVL(root, keys[i]);

    cout << "  preorder: ";
    preorder(root);
    cout << endl;
    cout << "  inorder: ";
    inorder(root);
    cout << endl;
    if (isBalanced(root))
        cout << "  all nodes balanced" << endl;
    else
        cout << "  tree is NOT balanced" << endl;
    cout << endl;

    freeTree(root);
}

int main() {
    int a[3] = {30, 20, 10};
    int b[3] = {10, 20, 30};
    int c[3] = {30, 10, 20};
    int d[3] = {10, 30, 20};

    runTest("(a) 30, 20, 10", a, 3);
    runTest("(b) 10, 20, 30", b, 3);
    runTest("(c) 30, 10, 20", c, 3);
    runTest("(d) 10, 30, 20", d, 3);

    return 0;
}