#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

TreeNode* insert(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    if (val < root->val) {
        root->left = insert(root->left, val);
    } else {
        root->right = insert(root->right, val);
    }
    return root;
}

int ans = -1;
int current_cnt = 0;

void reverseInorder(TreeNode* root, int k) {
    if (!root || current_cnt >= k) return;
    
    reverseInorder(root->right, k);
    
    current_cnt++;
    if (current_cnt == k) {
        ans = root->val;
        return;
    }
    
    reverseInorder(root->left, k);
}

void deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int main() {
    TreeNode* root = nullptr;
    for (int i = 0; i < 7; ++i) {
        int val;
        if (!(cin >> val)) return 0;
        root = insert(root, val);
    }
    int k;
    if (cin >> k) {
        reverseInorder(root, k);
        cout << ans << endl;
    }
    
    // Free memory
    deleteTree(root);
    
    return 0;
}
