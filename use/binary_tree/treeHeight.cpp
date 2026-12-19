#include <iostream>
#include <algorithm>
#include <cassert>

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int val) : data(val), left(nullptr), right(nullptr) {}
};

void deleteTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

int treeHeight(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + std::max(treeHeight(root->left), treeHeight(root->right));
}

void test_treeHeight() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    assert(treeHeight(root) == 3);
    deleteTree(root);

    assert(treeHeight(nullptr) == 0);

    std::cout << "treeHeight passed" << std::endl;
}

int main() {
    test_treeHeight();
    return 0;
}
