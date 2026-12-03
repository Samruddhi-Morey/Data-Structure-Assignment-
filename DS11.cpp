#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int id, score;
    Node *left, *right;

    Node(int i, int s) {
        id = i;
        score = s;
        left = right = NULL;
    }
};

// Insert candidate
Node* insert(Node* root, int id, int score) {
    if (!root) return new Node(id, score);

    if (id < root->id)
        root->left = insert(root->left, id, score);
    else if (id > root->id)
        root->right = insert(root->right, id, score);

    return root;
}

// Search candidate
Node* search(Node* root, int id) {
    if (!root || root->id == id) return root;

    if (id < root->id)
        return search(root->left, id);
    return search(root->right, id);
}

// Update score
void update(Node* root, int id, int score) {
    Node* t = search(root, id);
    if (t) t->score = score;
}

// Delete candidate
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
        root->score = t->score;
        root->right = deleteNode(root->right, t->id);
    }
    return root;
}

// Preorder
void preorder(Node* root) {
    if (!root) return;
    cout << root->id << ":" << root->score << " ";
    preorder(root->left);
    preorder(root->right);
}

// Inorder
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->id << ":" << root->score << " ";
    inorder(root->right);
}

// Postorder
void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->id << ":" << root->score << " ";
}

// Levelorder
void levelorder(Node* root) {
    if (!root) return;
    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* t = q.front();
        q.pop();
        cout << t->id << ":" << t->score << " ";

        if (t->left) q.push(t->left);
        if (t->right) q.push(t->right);
    }
}

// Max Heap for candidate ranking
void heapDemo() {
    priority_queue<pair<int, int>> heap;
    heap.push({90, 101});
    heap.push({75, 102});
    heap.push({95, 103});

    cout << "\nTop Candidate ID: " << heap.top().second;
}

int main() {
    Node* root = NULL;

    root = insert(root, 101, 90);
    root = insert(root, 102, 75);
    root = insert(root, 103, 95);

    update(root, 102, 85);

    cout << "Preorder: ";
    preorder(root);

    cout << "\nInorder: ";
    inorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\nLevelorder: ";
    levelorder(root);

    cout << "\nSearch 101: ";
    cout << (search(root, 101) ? "Found" : "Not Found");

    heapDemo();

    root = deleteNode(root, 101);
    return 0;
}
