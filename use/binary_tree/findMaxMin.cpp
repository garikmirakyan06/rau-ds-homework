#include <iostream>
#include <algorithm>
#include <stdexcept>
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

int findMax(TreeNode* root) {
    if (root == nullptr) {
        throw std::invalid_argument("findMax on empty tree");
    }
    int result = root->data;
    if (root->left != nullptr) {
        result = std::max(result, findMax(root->left));
    }
    if (root->right != nullptr) {
        result = std::max(result, findMax(root->right));
    }
    return result;
}

int findMin(TreeNode* root) {
    if (root == nullptr) {
        throw std::invalid_argument("findMin on empty tree");
    }
    int result = root->data;
    if (root->left != nullptr) {
        result = std::min(result, findMin(root->left));
    }
    if (root->right != nullptr) {
        result = std::min(result, findMin(root->right));
    }
    return result;
}

TreeNode* buildSample() {
    TreeNode* root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(8);
    root->left->left = new TreeNode(1);
    return root;
}

void test_findMax() {
    TreeNode* root = buildSample();
    assert(findMax(root) == 8);
    deleteTree(root);

    bool caught = false;
    try { findMax(nullptr); } catch (const std::invalid_argument&) { caught = true; }
    assert(caught);

    std::cout << "findMax passed" << std::endl;
}

void test_findMin() {
    TreeNode* root = buildSample();
    assert(findMin(root) == 1);
    deleteTree(root);

    bool caught = false;
    try { findMin(nullptr); } catch (const std::invalid_argument&) { caught = true; }
    assert(caught);

    std::cout << "findMin passed" << std::endl;
}

int main() {
    test_findMax();
    test_findMin();
    return 0;
}
