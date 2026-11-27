
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

// Build binary tree using level order traversal
Node* buildTree(vector<int>& arr) {
    if (arr.empty() || arr[0] == -1) {
        return nullptr;
    }

    Node* root = new Node(arr[0]);
    queue<Node*> q;
    q.push(root);

    int i = 1;

    while (!q.empty() && i < arr.size()) {
        Node* current = q.front();
        q.pop();

        // Create left child
        if (i < arr.size() && arr[i] != -1) {
            current->left = new Node(arr[i]);
            q.push(current->left);
        }
        i++;

        // Create right child
        if (i < arr.size() && arr[i] != -1) {
            current->right = new Node(arr[i]);
            q.push(current->right);
        }
        i++;
    }

    return root;
}

// Find Lowest Common Ancestor
Node* findLCA(Node* root, int n1, int n2) {
    if (root == nullptr) {
        return nullptr;
    }

    if (root->data == n1 || root->data == n2) {
        return root;
    }

    Node* leftLCA = findLCA(root->left, n1, n2);
    Node* rightLCA = findLCA(root->right, n1, n2);

    if (leftLCA != nullptr && rightLCA != nullptr) {
        return root;
    }

    if (leftLCA != nullptr) {
        return leftLCA;
    }

    return rightLCA;
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    int n1, n2;
    cin >> n1 >> n2;

    Node* root = buildTree(arr);

    Node* ans = findLCA(root, n1, n2);

    if (ans != nullptr) {
        cout << ans->data << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
