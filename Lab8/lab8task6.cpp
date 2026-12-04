/*
name: Muhammad Shahzaib Nazir
reg no: 543983
section: D

lab 8 task 6 - iterative insertion in a bst

what this program does:
- iterative insert adds a value without recursion
- builds a tree with the same inserts as task 5 and compares it with the recursive one
- builds a skewed tree with 10, 20, 30, 40, 50 and searches for 50

how iterative insertion works:
- if the tree is empty, the new node becomes the root
- otherwise walk down from the root and keep track of the parent
- if the value is smaller go left, if bigger go right
- if the value is equal, it is a duplicate so just return the root
- when cur becomes nullptr we are at the empty spot
- attach the new node to the parent's left or right pointer (depends on the value)

comparing the two trees:
both functions follow the same path so the trees come out the same.
the inorder and preorder lines match, and a same tree check also goes through it node by node.

skewed tree (10, 20, 30, 40, 50):
every value is bigger than the last one, so each one goes to the right.
the tree turns into a chain like a linked list.
searching for 50 compares 10, 20, 30, 40, 50 = 5 nodes.

why this is slower than a balanced tree:
in a skewed tree the height is n, so a search can need up to n comparisons, o(n).
in a balanced tree the height is about log n, so a search needs about log n comparisons.
as n grows, n grows much faster than log n. for 1000 nodes the skewed tree
may need 1000 comparisons but a balanced one needs only about 10.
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

// recursive insert from task 5 (for comparing)
Node* insertRecursive(Node* root, int value) {
    if (root == nullptr) {
        return createNode(value);
    }
    if (value < root->data) {
        root->left = insertRecursive(root->left, value);
    } else if (value > root->data) {
        root->right = insertRecursive(root->right, value);
    }
    return root;
}

Node* insertIterative(Node* root, int value) {
    Node* newNode = createNode(value);

    // empty tree, the new node is the root
    if (root == nullptr) {
        return newNode;
    }

    Node* cur = root;
    Node* parent = nullptr;

    while (cur != nullptr) {
        parent = cur;                           // remember where we came from
        if (value < cur->data) {
            cur = cur->left;
        } else if (value > cur->data) {
            cur = cur->right;
        } else {
            delete newNode;                     // duplicate, throw the new node away
            return root;
        }
    }

    // attach to the correct side of the parent
    if (value < parent->data) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    return root;
}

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

// returns true if both trees have the same shape and values
bool sameTree(Node* a, Node* b) {
    if (a == nullptr && b == nullptr) {
        return true;
    }
    if (a == nullptr || b == nullptr) {
        return false;
    }
    if (a->data != b->data) {
        return false;
    }
    return sameTree(a->left, b->left) && sameTree(a->right, b->right);
}

// searches and counts how many nodes were compared
int searchCount(Node* root, int key) {
    int count = 0;
    Node* cur = root;
    while (cur != nullptr) {
        count++;
        if (cur->data == key) {
            break;
        }
        if (key < cur->data) {
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return count;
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
    // same inserts as task 5, in the same order
    int values[9] = {40, 20, 60, 10, 30, 50, 70, 25, 20};

    Node* rootRec = nullptr;
    Node* rootIt = nullptr;
    for (int i = 0; i < 9; i++) {
        rootRec = insertRecursive(rootRec, values[i]);
        rootIt = insertIterative(rootIt, values[i]);
    }

    cout << "recursive tree inorder  : ";
    inorder(rootRec);
    cout << endl;
    cout << "iterative tree inorder  : ";
    inorder(rootIt);
    cout << endl;

    cout << "recursive tree preorder : ";
    preorder(rootRec);
    cout << endl;
    cout << "iterative tree preorder : ";
    preorder(rootIt);
    cout << endl;

    if (sameTree(rootRec, rootIt)) {
        cout << "both trees are the same" << endl;
    } else {
        cout << "the trees are different" << endl;
    }

    // skewed tree test
    cout << endl << "skewed tree" << endl;
    Node* skewed = nullptr;
    int skewValues[5] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        skewed = insertIterative(skewed, skewValues[i]);
    }
    cout << "preorder : ";
    preorder(skewed);
    cout << endl;
    cout << "nodes compared to find 50 : " << searchCount(skewed, 50) << endl;

    freeTree(rootRec);
    freeTree(rootIt);
    freeTree(skewed);
    return 0;
}
