
#include <iostream>
#include <vector>
#include <queue>
#include <map>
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

// Build binary tree using level order input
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

        if (i < arr.size() && arr[i] != -1) {
            current->left = new Node(arr[i]);
            q.push(current->left);
        }
        i++;

        if (i < arr.size() && arr[i] != -1) {
            current->right = new Node(arr[i]);
            q.push(current->right);
        }
        i++;
    }

    return root;
}

// Print vertical order traversal
void verticalOrder(Node* root) {
    if (root == nullptr) {
        return;
    }

    map<int, vector<int>> mp;
    queue<pair<Node*, int>> q;

    q.push({root, 0});

    while (!q.empty()) {
        Node* current = q.front().first;
        int hd = q.front().second;
        q.pop();

        mp[hd].push_back(current->data);

        if (current->left != nullptr) {
            q.push({current->left, hd - 1});
        }

        if (current->right != nullptr) {
            q.push({current->right, hd + 1});
        }
    }

    for (auto column : mp) {
        for (int value : column.second) {
            cout << value << " ";
        }
        cout << endl;
    }
}

int main() {
    int n;
    cin >> n;

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    Node* root = buildTree(arr);

    verticalOrder(root);

    return 0;
}
