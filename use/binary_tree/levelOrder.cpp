#include <iostream>
#include <sstream>
#include <string>
#include <queue>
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

void levelOrder(TreeNode* root) {
    if (root == nullptr) {
        std::cout << std::endl;
        return;
    }
    std::queue<TreeNode*> q;
    q.push(root);
    bool first = true;
    while (!q.empty()) {
        TreeNode* node = q.front();
        q.pop();

        if (!first) {
            std::cout << " ";
        }
        std::cout << node->data;
        first = false;

        if (node->left != nullptr) {
            q.push(node->left);
        }
        if (node->right != nullptr) {
            q.push(node->right);
        }
    }
    std::cout << std::endl;
}

std::string captureOutput(TreeNode* root) {
    std::ostringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    levelOrder(root);
    std::cout.rdbuf(old);
    return buffer.str();
}

void test_levelOrder() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    assert(captureOutput(root) == "1 2 3 4 5\n");
    deleteTree(root);

    assert(captureOutput(nullptr) == "\n");

    std::cout << "levelOrder passed" << std::endl;
}

int main() {
    test_levelOrder();
    return 0;
}
