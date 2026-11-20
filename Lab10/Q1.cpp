// name: Muhammad Shahzaib Nazir
// registration no: 543983
// section: D

// lab 10 task 1: bst deletion

#include <iostream>
using namespace std;

// node structure
struct Node {
    int data;
    Node *left, *right;
    int height;
};

// new node creation
Node* newNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    n->height = 1;
    return n;
}

// plain bst insert, duplicates ignored
Node* insertBST(Node* root, int value) {
    if (root == nullptr)            // check if empty
        return newNode(value);
    if (value < root->data)         // move left recursively
        root->left = insertBST(root->left, value);
    else if (value > root->data)     // move right recursively
        root->right = insertBST(root->right, value);
    return root;
}

// smallest node in a subtree 
Node* findMin(Node* root) {
    while (root->left != nullptr)       // keep going left
        root = root->left;
    return root;
}

// deleting a node from a bst
Node* deleteBST(Node* root, int value) {
    // empty tree or key not found
    if (root == nullptr)
        return nullptr;

    if (value < root->data) {       // go left
        root->left = deleteBST(root->left, value);
    }
    else if (value > root->data) {      // go right
        root->right = deleteBST(root->right, value);
    }
    else {
        // found the node to delete
        if (root->left == nullptr) {
            // leaf or only right child
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            // only left child
            Node* temp = root->left;
            delete root;
            return temp;
        }
        else {
            // two children
            Node* succ = findMin(root->right);
            root->data = succ->data;
            root->right = deleteBST(root->right, succ->data);
        }
    }
    return root;
}

// print in order
void inorder(Node* root) {
    if (root == nullptr)        
        return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// print in order with message
void showInorder(Node* root) {
    cout << "inorder: ";
    if (root == nullptr)
        cout << "(empty)";
    inorder(root);
    cout << endl;
}

// free all nodes in a tree
void freeTree(Node* root) {
    if (root == nullptr)
        return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    int keys[8] = {50, 30, 70, 20, 40, 60, 80, 65};

    for (int i = 0; i < 8; i++)
        root = insertBST(root, keys[i]);        // build the tree

    cout << "starting tree" << endl;
    showInorder(root);

    // prediction: leaf, so just removed. 30 40 50 60 65 70 80
    cout << endl << "delete 20 (leaf)" << endl;
    root = deleteBST(root, 20);
    showInorder(root);

    // prediction: one child (65), 65 takes its place. 30 40 50 65 70 80
    cout << endl << "delete 60 (one child)" << endl;
    root = deleteBST(root, 60);
    showInorder(root);

    // prediction: two children, successor is 65 so root becomes 65.
    // result 30 40 65 70 80
    cout << endl << "delete 50 (two children, root)" << endl;
    root = deleteBST(root, 50);
    showInorder(root);
    cout << "new root is " << root->data << endl;

    // missing key, nothing should change
    cout << endl << "delete 99 (not in tree)" << endl;
    root = deleteBST(root, 99);
    showInorder(root);

    freeTree(root);
    root = nullptr;

    // empty tree
    cout << endl << "delete 10 from empty tree" << endl;
    root = deleteBST(root, 10);
    showInorder(root);

    // only one node
    cout << endl << "tree with only 10, delete 10" << endl;
    root = insertBST(root, 10);
    root = deleteBST(root, 10);
    if (root == nullptr)
        cout << "root is nullptr now" << endl;
    showInorder(root);

    // free whatever is left before exit
    freeTree(root);
    return 0;
}