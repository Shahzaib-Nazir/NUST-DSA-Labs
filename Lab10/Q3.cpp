// name: Muhammad Shahzaib Nazir
// registration no: 543983
// section: D

// lab 10 task 3: avl insertion and deletion

#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    int height;
};

Node* newNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    n->height = 1;
    return n;
}

int height(Node* n) {
    if (n == nullptr)
        return 0;
    return n->height;
}

int getBalance(Node* n) {
    if (n == nullptr)
        return 0;
    return height(n->left) - height(n->right);
}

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

// fixes the height and balance of one node, used by insert and delete
Node* rebalance(Node* root) {
    updateHeight(root);
    int bf = getBalance(root);

    if (bf > 1) {
        if (getBalance(root->left) >= 0) {
            cout << "  imbalance at " << root->data << ": right rotate";
            cout << " (child bf " << getBalance(root->left) << ")" << endl;
            return rightRotate(root);
        }
        else {
            cout << "  imbalance at " << root->data << ": left then right rotate" << endl;
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }
    }
    if (bf < -1) {
        if (getBalance(root->right) <= 0) {
            cout << "  imbalance at " << root->data << ": left rotate";
            cout << " (child bf " << getBalance(root->right) << ")" << endl;
            return leftRotate(root);
        }
        else {
            cout << "  imbalance at " << root->data << ": right then left rotate" << endl;
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }
    }
    return root;
}

// inserts a value into an avl tree and return the new root
Node* insertAVL(Node* root, int value) {
    if (root == nullptr)
        return newNode(value);

    if (value < root->data)
        root->left = insertAVL(root->left, value);
    else if (value > root->data)
        root->right = insertAVL(root->right, value);
    else
        return root;

    return rebalance(root);
}

// smallest node in a subtree
Node* findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;
    return root;
}

// deletes a value from an avl tree and returns new root
Node* deleteAVL(Node* root, int value) {
    if (root == nullptr)
        return nullptr;

    if (value < root->data) {
        root->left = deleteAVL(root->left, value);
    }
    else if (value > root->data) {
        root->right = deleteAVL(root->right, value);
    }
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        else {
            // two children, use inorder successor
            Node* succ = findMin(root->right);
            root->data = succ->data;
            root->right = deleteAVL(root->right, succ->data);
        }
    }

    return rebalance(root);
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

// prints key, height and balance factor of every node
void printDetails(Node* root) {
    if (root == nullptr)
        return;
    printDetails(root->left);
    cout << "    key " << root->data << "  height " << root->height
         << "  bf " << getBalance(root) << endl;
    printDetails(root->right);
}

bool isBalanced(Node* root) {
    if (root == nullptr)
        return true;
    int bf = getBalance(root);
    if (bf < -1 || bf > 1)
        return false;
    return isBalanced(root->left) && isBalanced(root->right);
}

void show(Node* root) {
    cout << "  preorder: ";
    if (root == nullptr)
        cout << "(empty)";
    preorder(root);
    cout << endl;
    cout << "  inorder: ";
    if (root == nullptr)
        cout << "(empty)";
    inorder(root);
    cout << endl;
    printDetails(root);
    if (isBalanced(root))
        cout << "  all nodes balanced" << endl;
    else
        cout << "  tree is NOT balanced" << endl;
}

void freeTree(Node* root) {
    if (root == nullptr)
        return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    int keys[7] = {30, 20, 40, 10, 25, 50, 5};

    cout << "inserting 30, 20, 40, 10, 25, 50, 5" << endl;
    for (int i = 0; i < 7; i++)
        root = insertAVL(root, keys[i]);
    show(root);

    // 40 only has a right child, 30 goes to bf 2 with left child 20 at bf 1
    // so we expect a right rotate at 30
    cout << endl << "delete 50" << endl;
    root = deleteAVL(root, 50);
    show(root);

    // no ancestor should go out of balance here, so no rotation
    cout << endl << "delete 40" << endl;
    root = deleteAVL(root, 40);
    show(root);

    // missing key
    cout << endl << "delete 99 (not in tree)" << endl;
    root = deleteAVL(root, 99);
    show(root);

    freeTree(root);
    root = nullptr;

    // empty tree
    cout << endl << "delete 10 from empty tree" << endl;
    root = deleteAVL(root, 10);
    show(root);

    // one node
    cout << endl << "one node tree (10), delete 10" << endl;
    root = insertAVL(root, 10);
    root = deleteAVL(root, 10);
    if (root == nullptr)
        cout << "  root is nullptr now" << endl;
    show(root);

    // heavy child with bf 0
    // 20 has left child 10 with two kids and no right child.
    // deleting 30 makes 20 left heavy and 10 has bf 0, so one right rotate
    cout << endl << "bf 0 test: insert 20, 10, 30, 5, 15 then delete 30" << endl;
    int t[5] = {20, 10, 30, 5, 15};
    for (int i = 0; i < 5; i++)
        root = insertAVL(root, t[i]);
    show(root);
    cout << "  deleting 30" << endl;
    root = deleteAVL(root, 30);
    show(root);

    // free everything that is left
    freeTree(root);
    return 0;
}