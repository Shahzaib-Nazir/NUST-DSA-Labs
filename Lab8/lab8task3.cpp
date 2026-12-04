/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 8 task 3 - iterative traversals using a stack

what this program does:
- iterative preorder and inorder with no recursion
- also has the recursive versions from task 1 so the outputs can be compared

why a stack:
a stack is last in first out, so it works like the recursion does.
the recursion remembers where to come back to, here the stack remembers that.

preorder (root, left, right):
- push the root
- pop a node and print it
- push the right child first, then the left child
- right goes in first so left comes out first, because the stack is last in first out
- repeat until the stack is empty

inorder (left, root, right):
- keep a current pointer, start at the root
- while current is not null, push it and move to its left child
- when current is null, pop a node, print it, then move to its right child
- repeat until current is null and the stack is empty
- the stack holds the nodes we still need to come back to after going left

expected output (same as task 1):
preorder : 40 20 10 30 60 50 70
inorder  : 10 20 30 40 50 60 70

time is o(n). extra space is o(h) for the stack, h is the tree height.
*/

#include <iostream>
#include <stack>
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

// recursive versions from task 1 (for comparing)
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void preorderIterative(Node* root) {
    if (root == nullptr) {
        return;                         // empty tree
    }

    stack<Node*> s;
    s.push(root);

    while (!s.empty()) {
        Node* cur = s.top();            // take the top node
        s.pop();
        cout << cur->data << " ";

        if (cur->right != nullptr) {
            s.push(cur->right);         // right first so it comes out last
        }
        if (cur->left != nullptr) {
            s.push(cur->left);          // left on top, comes out next
        }
    }
}

void inorderIterative(Node* root) {
    stack<Node*> s;
    Node* cur = root;

    while (cur != nullptr || !s.empty()) {
        // go as far left as possible, remember the nodes on the way
        while (cur != nullptr) {
            s.push(cur);
            cur = cur->left;
        }

        // nothing left to go to, so visit the last node we saved
        cur = s.top();
        s.pop();
        cout << cur->data << " ";

        // now do its right side
        cur = cur->right;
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

    cout << "preorder  recursive : ";
    preorder(root);
    cout << endl;
    cout << "preorder  iterative : ";
    preorderIterative(root);
    cout << endl;

    cout << "inorder   recursive : ";
    inorder(root);
    cout << endl;
    cout << "inorder   iterative : ";
    inorderIterative(root);
    cout << endl;

    // empty tree test
    cout << endl << "empty tree" << endl;
    cout << "preorder  iterative : ";
    preorderIterative(nullptr);
    cout << "(nothing printed)" << endl;
    cout << "inorder   iterative : ";
    inorderIterative(nullptr);
    cout << "(nothing printed)" << endl;

    freeTree(root);
    return 0;
}
