#include <iostream>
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

bool areIdentical(TreeNode* a, TreeNode* b) {
    if (a == nullptr && b == nullptr) {
        return true;
    }
    if (a == nullptr || b == nullptr) {
        return false;
    }
    return a->data == b->data
        && areIdentical(a->left, b->left)
        && areIdentical(a->right, b->right);
}

void test_areIdentical() {
    TreeNode* tree1 = new TreeNode(1);
    tree1->left = new TreeNode(2);
    tree1->right = new TreeNode(3);

    TreeNode* tree2 = new TreeNode(1);
    tree2->left = new TreeNode(2);
    tree2->right = new TreeNode(3);

    assert(areIdentical(tree1, tree2));

    tree2->left->left = new TreeNode(4);
    assert(!areIdentical(tree1, tree2));

    deleteTree(tree1);
    deleteTree(tree2);

    std::cout << "areIdentical passed" << std::endl;
}

int main() {
    test_areIdentical();
    return 0;
}
