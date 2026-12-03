#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int id, qty;
    Node *left, *right;

    Node(int i, int q) {
        id = i;
        qty = q;
        left = right = NULL;
    }
};

// Insert product
Node* insert(Node* root, int id, int qty) {
    if (!root) return new Node(id, qty);

    if (id < root->id)
        root->left = insert(root->left, id, qty);
    else if (id > root->id)
        root->right = insert(root->right, id, qty);

    return root;
}

// Search product
Node* search(Node* root, int id) {
    if (!root || root->id == id) return root;

    if (id < root->id)
        return search(root->left, id);
    return search(root->right, id);
}

// Update stock
void update(Node* root, int id, int qty) {
    Node* t = search(root, id);
    if (t) t->qty = qty;
}

// Delete product
Node* deleteNode(Node* root, int id) {
    if (!root) return root;

    if (id < root->id)
        root->left = deleteNode(root->left, id);
    else if (id > root->id)
        root->right = deleteNode(root->right, id);
    else {
        if (!root->left) return root->right;
        if (!root->right) return root->left;

        Node* t = root->right;
        while (t->left) t = t->left;

        root->id = t->id;
        root->qty = t->qty;
        root->right = deleteNode(root->right, t->id);
    }
    return root;
}

// Preorder
void preorder(Node* root) {
    if (!root) return;
    cout << root->id << ":" << root->qty << " ";
    preorder(root->left);
    preorder(root->right);
}

// Inorder
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->id << ":" << root->qty << " ";
    inorder(root->right);
}

// Postorder
void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->id << ":" << root->qty << " ";
}

// Levelorder
void levelorder(Node* root) {
    if (!root) return;
    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* t = q.front();
        q.pop();
        cout << t->id << ":" << t->qty << " ";

        if (t->left) q.push(t->left);
        if (t->right) q.push(t->right);
    }
}

// Heap for urgent restocking
void heapDemo() {
    priority_queue<pair<int, int>> heap;
    heap.push({5, 101});
    heap.push({2, 102});
    heap.push({10, 103});

    cout << "\nUrgent Product ID: " << heap.top().second;
}

int main() {
    Node* root = NULL;

    root = insert(root, 101, 50);
    root = insert(root, 102, 10);
    root = insert(root, 103, 5);

    update(root, 102, 20);

    cout << "Preorder: ";
    preorder(root);

    cout << "\nInorder: ";
    inorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\nLevelorder: ";
    levelorder(root);

    cout << "\nSearch 102: ";
    cout << (search(root, 102) ? "Found" : "Not Found");

    heapDemo();

    root = deleteNode(root, 101);
    return 0;
}
