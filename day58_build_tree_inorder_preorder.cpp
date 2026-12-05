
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

Node* buildTree(vector<int>& preorder,
                int& preIndex,
                int inStart,
                int inEnd,
                unordered_map<int, int>& inMap) {

    if (inStart > inEnd)
        return nullptr;

    int rootValue = preorder[preIndex++];
    Node* root = new Node(rootValue);

    int position = inMap[rootValue];

    root->left = buildTree(preorder, preIndex,
                           inStart, position - 1, inMap);

    root->right = buildTree(preorder, preIndex,
                            position + 1, inEnd, inMap);

    return root;
}

void postorder(Node* root) {
    if (root == nullptr)
        return;

    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

int main() {
    int n;
    cin >> n;

    vector<int> preorder(n), inorder(n);

    for (int i = 0; i < n; i++)
        cin >> preorder[i];

    for (int i = 0; i < n; i++)
        cin >> inorder[i];

    unordered_map<int, int> inMap;

    for (int i = 0; i < n; i++)
        inMap[inorder[i]] = i;

    int preIndex = 0;

    Node* root = buildTree(preorder, preIndex,
                           0, n - 1, inMap);

    postorder(root);

    cout << endl;
    return 0;
}
