
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = nullptr;
    }
};

Node* buildTree(vector<int>& inorder, vector<int>& postorder,
                int& postIndex, int inStart, int inEnd,
                unordered_map<int, int>& inMap) {

    if (inStart > inEnd)
        return nullptr;

    int rootValue = postorder[postIndex--];
    Node* root = new Node(rootValue);

    int position = inMap[rootValue];

    root->right = buildTree(inorder, postorder, postIndex,
                            position + 1, inEnd, inMap);

    root->left = buildTree(inorder, postorder, postIndex,
                           inStart, position - 1, inMap);

    return root;
}

void preorder(Node* root) {
    if (root == nullptr)
        return;

    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

int main() {
    int n;
    cin >> n;

    vector<int> inorder(n), postorder(n);

    for (int i = 0; i < n; i++)
        cin >> inorder[i];

    for (int i = 0; i < n; i++)
        cin >> postorder[i];

    unordered_map<int, int> inMap;

    for (int i = 0; i < n; i++)
        inMap[inorder[i]] = i;

    int postIndex = n - 1;

    Node* root = buildTree(inorder, postorder, postIndex,
                           0, n - 1, inMap);

    preorder(root);
    cout << endl;

    return 0;
}
