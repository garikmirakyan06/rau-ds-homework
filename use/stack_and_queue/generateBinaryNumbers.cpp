#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <cassert>

std::vector<std::string> generateBinaryNumbers(int n) {
    std::vector<std::string> result;
    std::queue<std::string> q;
    q.push("1");
    for (int i = 0; i < n; i++) {
        std::string current = q.front();
        q.pop();
        result.push_back(current);
        q.push(current + "0");
        q.push(current + "1");
    }
    return result;
}

void test_generateBinaryNumbers() {
    assert((generateBinaryNumbers(5) == std::vector<std::string>{"1", "10", "11", "100", "101"}));

    assert(generateBinaryNumbers(0).empty());

    std::cout << "generateBinaryNumbers passed" << std::endl;
}

int main() {
    test_generateBinaryNumbers();
    return 0;
}
