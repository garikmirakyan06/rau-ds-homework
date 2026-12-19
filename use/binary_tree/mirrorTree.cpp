#include <iostream>
#include <utility>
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

void mirrorTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    std::swap(root->left, root->right);
    mirrorTree(root->left);
    mirrorTree(root->right);
}

void test_mirrorTree() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);

    mirrorTree(root);
    assert(root->left->data == 3 && root->right->data == 2 && root->right->right->data == 4);

    TreeNode* single = new TreeNode(5);
    mirrorTree(single);
    assert(single->left == nullptr && single->right == nullptr);

    deleteTree(root);
    deleteTree(single);

    std::cout << "mirrorTree passed" << std::endl;
}

int main() {
    test_mirrorTree();
    return 0;
}
