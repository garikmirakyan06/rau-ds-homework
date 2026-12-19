#include <iostream>
#include <sstream>
#include <string>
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

void printValue(int value, bool& first) {
    if (!first) {
        std::cout << " ";
    }
    std::cout << value;
    first = false;
}

void preorderHelper(TreeNode* node, bool& first) {
    if (node == nullptr) {
        return;
    }
    printValue(node->data, first);
    preorderHelper(node->left, first);
    preorderHelper(node->right, first);
}

void inorderHelper(TreeNode* node, bool& first) {
    if (node == nullptr) {
        return;
    }
    inorderHelper(node->left, first);
    printValue(node->data, first);
    inorderHelper(node->right, first);
}

void postorderHelper(TreeNode* node, bool& first) {
    if (node == nullptr) {
        return;
    }
    postorderHelper(node->left, first);
    postorderHelper(node->right, first);
    printValue(node->data, first);
}

void preorder(TreeNode* root) {
    bool first = true;
    preorderHelper(root, first);
    std::cout << std::endl;
}

void inorder(TreeNode* root) {
    bool first = true;
    inorderHelper(root, first);
    std::cout << std::endl;
}

void postorder(TreeNode* root) {
    bool first = true;
    postorderHelper(root, first);
    std::cout << std::endl;
}

std::string captureOutput(void (*traversal)(TreeNode*), TreeNode* root) {
    std::ostringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    traversal(root);
    std::cout.rdbuf(old);
    return buffer.str();
}

TreeNode* buildSample() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    return root;
}

void test_preorder() {
    TreeNode* root = buildSample();
    assert(captureOutput(preorder, root) == "1 2 3\n");
    deleteTree(root);

    assert(captureOutput(preorder, nullptr) == "\n");

    std::cout << "preorder passed" << std::endl;
}

void test_inorder() {
    TreeNode* root = buildSample();
    assert(captureOutput(inorder, root) == "2 1 3\n");
    deleteTree(root);

    assert(captureOutput(inorder, nullptr) == "\n");

    std::cout << "inorder passed" << std::endl;
}

void test_postorder() {
    TreeNode* root = buildSample();
    assert(captureOutput(postorder, root) == "2 3 1\n");
    deleteTree(root);

    assert(captureOutput(postorder, nullptr) == "\n");

    std::cout << "postorder passed" << std::endl;
}

int main() {
    test_preorder();
    test_inorder();
    test_postorder();
    return 0;
}
